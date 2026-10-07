## C24 Real-Time Tick Aggregator

**Problem in one line:** Ingest (symbol, price, ts) ticks that may arrive late and answer open/high/low/close/vwap for fixed-length time bars.

**Key idea:** Never store ticks. Keep one running accumulator per (symbol, ts / duration). Decide open and close by timestamp, not by arrival order, and drop ticks that are more than 500 ms behind the newest accepted tick for that symbol.

**Step by step:**
1. `maxTs[symbol]` = newest accepted timestamp. A new symbol just records it. Otherwise drop the tick if `ts < maxTs - 500`, else `maxTs = max(maxTs, ts)`.
2. Find the accumulator `bars[symbol][ts / duration]` (created on first use).
3. `ts < firstTs` (strict) → this tick becomes open. Strict means that on a tie the first arrival keeps open.
4. `ts >= lastTs` → this tick becomes close. `>=` means that on a tie the last arrival wins close.
5. Update high, low, sum and count.
6. `getBar(sym, t)`: look up bar `t / duration`. If it's missing, return nullopt. Otherwise return open, high, low, close and `sum / count`.

**Worked example:** duration = 1000.

| Tick | maxTs before | Accepted? | Bar 1 after |
|---|---|---|---|
| A 10 @1200 | – | yes | open 10, close 10, high 10, low 10 |
| A 12 @1900 | 1200 | yes | close 12 (1900 ≥ 1200), high 12 |
| A 11 @1500 | 1900 | yes (1500 ≥ 1400) | open/close unchanged, sum 33, count 3 |
| A 9 @1300 | 1900 | **no** (1300 < 1400) | unchanged |

`BAR A 1000` → open 10, high 12, low 10, close 12, vwap 11.

**Complexity:** O(1) average per tick and per query (hash lookups). Memory is O(number of non-empty bars).

**Edge cases / traps:**
- `ts == maxTs - 500` is still accepted. Only strictly older ticks are dropped.
- A dropped tick changes nothing, including `maxTs`.
- The late check is per symbol, not global.
- Out-of-order ticks inside a bar: open is the smallest ts and close the largest ts, not the first and last to arrive.
- The tie rules are first arrival for open (strict `<`) and last arrival for close (`>=`).
- `getBar` with an unaligned `t` means the bar containing `t`.
- Unknown symbol or empty bar → nullopt.
- Prices can be negative, so initialise high/low to ±1e18, not 0.

**If the interviewer asks:**
- *Real volumes?* Store `sum(price·volume)` and `sum(volume)`; vwap is their ratio.
- *Memory grows forever?* Bars older than `maxTs - 500 - duration` can never change, so emit them and evict them.
- *Many readers and one writer?* Lock per symbol, or shard symbols across threads.
- *Why a hash map of bars and not a vector?* Timestamps are sparse and unbounded, so most bar indices would be empty.

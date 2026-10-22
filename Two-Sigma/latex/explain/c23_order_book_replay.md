## C23 Order Book Replay
**Problem in one line:** Replay ADD / CANCEL / TRADE events to maintain bid and ask levels, and answer best bid, best ask and VWAP over a time window of trades.

**Key idea:** Keep a map of live orders and two sorted `price → total qty` maps, so the best price is always `begin()`. Trades arrive in time order, so prefix sums plus binary search answer VWAP in O(log T).

**Step by step:**
1. ADD: store the order and add its quantity at its side's price level.
2. CANCEL: if the order is known, subtract its remaining quantity from its level and erase it.
3. TRADE: if the order is known, `filled = min(event qty, remaining)`. Reduce its level (at its **resting** price), and the order, removing it at 0. Record the trade at the **event's** price.
4. `changeLevel`: `level += delta`, and erase the level when it reaches 0.
5. `bestBid` is `bids.begin()` (sorted with `greater<>`), and `bestAsk` is `asks.begin()`.
6. VWAP(a, b): `lo = lower_bound(a)` and `hi = upper_bound(b)` on the trade timestamps. The answer is `(PV[hi] − PV[lo]) / (Q[hi] − Q[lo])`, or 0 if there's no quantity.

**Worked example:**

| Event | Bids | Asks | Trades |
|---|---|---|---|
| ADD a BUY 100×5 | 100:5 | | |
| ADD b SELL 102×3 | 100:5 | 102:3 | |
| ADD c BUY 101×2 | 101:2, 100:5 | 102:3 | |
| TRADE c @101×2 t=3 | 100:5 | 102:3 | (3, 101, 2) |
| TRADE a @99×1 t=5 | 100:4 | 102:3 | (5, 99, 1) |

Best bid = 100, best ask = 102. VWAP(0, 10) = (101·2 + 99·1) / 3 = 100.333333.

**Complexity:** O(log P) per event, where P is the number of price levels. O(log T) per VWAP query. Space O(orders + levels + trades).

**Edge cases / traps:**
- Ignore a CANCEL or TRADE for an unknown or already-gone id, and record no trade for it.
- A TRADE fills at most the remaining quantity.
- The book level uses the order's resting price, while VWAP uses the event's price.
- Erase empty levels, or a level with quantity 0 shows up as the best price.
- No trades in the window → 0.0. Use `long double` for the price × qty sums.

**If the interviewer asks:**
- *Why `map` and not a heap?* Levels need update and erase by price, and a heap can't erase an arbitrary element cheaply.
- *Trades out of time order?* Use a Fenwick tree or segment tree indexed by compressed timestamp.
- *Per-order FIFO at each level?* Store a `list` of order ids per price level (price-time priority).
- *Floating-point error?* Keep `price*qty` sums in integers (`__int128`) and divide once at the end.

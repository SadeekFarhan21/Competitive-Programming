# C24. Real-Time Tick Aggregator

## Statement

A trading desk receives price ticks for many symbols and draws candlestick charts from them. Each candle (a **bar**) summarizes the ticks of one symbol in a fixed time interval. The feed is not perfectly ordered: a tick may arrive up to $500$ ms later than ticks with larger timestamps.

A tick is a triple `(symbol, price, ts)`, where `ts` is a timestamp in milliseconds. The bar duration $D$ is fixed. A tick belongs to the bar with index $\lfloor ts / D \rfloor$.

**Late ticks.** For each symbol, let $M$ be the largest timestamp among the ticks of that symbol accepted so far. A new tick with $ts < M - 500$ is **dropped** and changes nothing. A tick with $ts \ge M - 500$ is accepted (so $ts = M - 500$ is still accepted). The first tick of a symbol is always accepted.

For a bar with at least one accepted tick:

- `open` is the price of the tick with the smallest timestamp in the bar. If several ticks share that timestamp, take the one that arrived first.
- `close` is the price of the tick with the largest timestamp in the bar. If several ticks share that timestamp, take the one that arrived last.
- `high` and `low` are the largest and smallest prices in the bar.
- `vwap` is the mean price of the ticks in the bar (every tick has volume $1$).

`getBar(symbol, t)` returns the bar with index $\lfloor t / D \rfloor$ for that symbol; $t$ does not need to be a multiple of $D$. If the bar has no accepted ticks, or the symbol is unknown, it returns nothing.

Implement the class below.

```
struct Bar {
    double open = 0, high = 0, low = 0, close = 0, vwap = 0;
};

class TickAggregator {
public:
    explicit TickAggregator(long long barDurationMs);
    void ingest(const string& symbol, double price, long long tsMs);
    optional<Bar> getBar(const string& symbol, long long tStart);
};
```

## Input

The first line contains the bar duration $D$ in milliseconds. Then the input contains one command per line, until the end of input:

- `TICK sym price ts`: call `ingest(sym, price, ts)`.
- `BAR sym t`: call `getBar(sym, t)`.

A symbol is a non-empty string of letters and digits. A price is written as a decimal number, such as `101`, `-2.25` or `0.5`.

## Output

For each `BAR` command, print one line. If the bar exists, print `open high low close vwap`, separated by spaces, each with exactly $6$ digits after the decimal point. Otherwise print `NONE`.

## Constraints

- $1 \le D \le 6 \cdot 10^4$
- At most $1.3 \cdot 10^5$ `TICK` commands and at most $5 \cdot 10^4$ `BAR` commands.
- At most $200$ distinct symbols.
- $0 \le ts, t \le 10^{18}$
- Every price is a multiple of $0.25$ with $|\text{price}| \le 10^6$. Prices may be negative.

## Examples

```input
1000
TICK A 10 1500
TICK A 12 1200
TICK A 14 1200
TICK A 11 1800
TICK A 9 1300
TICK A 50 1299
TICK A 13 1800
TICK A 8 2100
TICK B -2.25 0
BAR A 1000
BAR A 1999
BAR A 2500
BAR A 0
BAR B 999
BAR C 0
```

## Note

All ticks of `A` except the one at $2100$ fall into bar $1$ (timestamps $1000$ to $1999$).

The two ticks at $1200$ arrive after the tick at $1500$, but $1200 \ge 1500 - 500$, so they are accepted. After the tick at $1800$ we have $M = 1800$. The tick at $1300$ is exactly $500$ ms late and is accepted. The tick at $1299$ is $501$ ms late and is dropped: its price $50$ appears nowhere.

Bar $1$ of `A` holds the prices $10, 12, 14, 11, 9, 13$ (in arrival order). The smallest timestamp is $1200$, shared by $12$ and $14$; $12$ arrived first, so `open` is $12$. The largest timestamp is $1800$, shared by $11$ and $13$; $13$ arrived last, so `close` is $13$. `high` is $14$, `low` is $9$, and `vwap` is $69 / 6 = 11.5$. The queries at $t = 1000$ and $t = 1999$ both ask for bar $1$.

Bar $2$ of `A` holds only the price $8$. Bar $0$ of `A` is empty, so it prints `NONE`. Bar $0$ of `B` holds only $-2.25$. Symbol `C` is unknown, so it prints `NONE`.

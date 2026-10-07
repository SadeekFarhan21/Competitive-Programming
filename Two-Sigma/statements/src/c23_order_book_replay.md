# C23. Order Book Replay and VWAP

## Statement

A market-data team replays the day's event log for one instrument to rebuild its order book. While replaying, analysts want to see the best prices on each side and the volume-weighted average price (VWAP) of the trades that happened in a time window.

Each event has a type, an order id, and some fields:

- **ADD** `(orderId, side, price, quantity, timestamp)`: a new order rests on the book. `side` is `BUY` or `SELL`. Order ids are unique: an id is never added twice.
- **CANCEL** `(orderId)`: remove whatever quantity of the order still rests on the book. If the order is unknown or already gone, ignore the event.
- **TRADE** `(orderId, price, quantity, timestamp)`: the resting order `orderId` is executed. The executed quantity is $\min(\text{quantity}, \text{remaining})$, where `remaining` is the order's resting quantity. The order's remaining quantity drops by that amount, and the order is removed when it reaches $0$. A trade is recorded with the event's timestamp, the **event's** price (not the order's price), and the executed quantity. If the order is unknown or already gone, ignore the event and record no trade.

The queries are:

- `bestBid()`: the highest price among resting `BUY` orders, or nothing if there are none.
- `bestAsk()`: the lowest price among resting `SELL` orders, or nothing if there are none.
- `vwap(a, b)`: over all recorded trades with $a \le \text{timestamp} \le b$, the value $\sum (\text{price} \cdot \text{qty}) / \sum \text{qty}$. If there are no such trades, the answer is $0$.

Implement the class below.

```
struct Event {
    string type;      // ADD, CANCEL, TRADE
    string orderId;
    string side;      // BUY or SELL (ADD only)
    int price = 0;
    int quantity = 0;
    long long timestamp = 0;
};

class OrderBookReplayer {
public:
    void process(const Event& e);
    optional<int> bestBid() const;
    optional<int> bestAsk() const;
    double vwap(long long windowStart, long long windowEnd);
};
```

## Input

The input contains one command per line, until the end of input. The commands are:

- `ADD id side price qty ts`: process an ADD event.
- `CANCEL id`: process a CANCEL event.
- `TRADE id price qty ts`: process a TRADE event.
- `BID`: query `bestBid()`.
- `ASK`: query `bestAsk()`.
- `VWAP a b`: query `vwap(a, b)`.

An order id is a non-empty string of letters and digits.

## Output

For each `BID` or `ASK` command, print the price on its own line, or `NONE` if that side of the book is empty.

For each `VWAP` command, print the value with exactly $6$ digits after the decimal point.

## Constraints

- At most $1.5 \cdot 10^5$ ADD / CANCEL / TRADE events and at most $3 \cdot 10^4$ queries.
- The timestamps of ADD and TRADE events are non-decreasing in input order.
- $1 \le \text{price} \le 10^6$, $1 \le \text{qty} \le 10^9$.
- $0 \le a \le b$ in every `VWAP` query.

## Examples

```input
ADD b1 BUY 100 10 1
ADD b2 BUY 101 5 2
ADD s1 SELL 103 8 3
BID
ASK
TRADE b2 101 3 4
TRADE b2 100 9 5
BID
TRADE zz 50 5 6
CANCEL s1
CANCEL s1
ASK
VWAP 4 5
VWAP 5 100
VWAP 6 10
```

## Note

After the three ADD events the bids are $100$ and $101$ and the only ask is $103$, so `BID` prints `101` and `ASK` prints `103`.

The first TRADE executes $\min(3, 5) = 3$ of `b2` at price $101$; `b2` has $2$ left. The second TRADE asks for $9$ but only $2$ remain, so it executes $2$ at the event price $100$ and removes `b2`. Now the best bid is `b1` at $100$.

The TRADE on `zz` refers to an unknown order and is ignored. The first CANCEL removes `s1`; the second is ignored. The sell side is empty, so `ASK` prints `NONE`.

The recorded trades are $(t=4, 101, 3)$ and $(t=5, 100, 2)$. For the window $[4, 5]$ the VWAP is $(303 + 200) / 5 = 100.6$. The window $[5, 100]$ holds only the second trade, giving $100$. The window $[6, 10]$ holds no trades, giving $0$.

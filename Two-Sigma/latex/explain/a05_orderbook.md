## A05 Orderbook
**Problem in one line:** Process buy/sell orders in sequence, matching crossing prices, and return the total amount left in the backlog (mod 1e9+7).

**Key idea:** Max-heap of buys, min-heap of sells. An incoming order trades against the best opposite order while the prices cross, then any remainder rests in its own heap.

**Step by step:**
1. `buys` = max-heap on price, `sells` = min-heap on price; entries are `(price, amount)`.
2. Buy order: while amount > 0 and best sell price <= buy price, pop it, trade `min(amounts)`, push the sell's remainder back if it isn't used up (`buyFromSells`; a sell order uses `sellToBuys` the same way).
3. Sell order: same, against the best buy while best buy price >= sell price.
4. Push whatever is left of the incoming order into its own heap.
5. Sum all remaining amounts, taking `% MOD` as you add.

**Worked example:** orders = `[[10,5,buy],[15,2,sell],[25,1,sell],[30,4,buy]]`

| Order | What happens | Buys | Sells |
|---|---|---|---|
| buy 5 @10 | no sells | (10,5) | — |
| sell 2 @15 | best buy 10 < 15, no cross | (10,5) | (15,2) |
| sell 1 @25 | no cross | (10,5) | (15,2),(25,1) |
| buy 4 @30 | eats 2 @15, then 1 @25, 1 left rests | (30,1),(10,5) | — |

Backlog = 1 + 5 = **6**.

**Complexity:** O(n log n) time, O(n) space.

**Edge cases / traps:**
- Amounts up to 1e9 and add up: use `long long`; mod only when summing.
- Crossing includes equality (`<=` for buys, `>=` for sells).
- A partly used resting order must be pushed back with its remainder.
- An incoming order may sweep many price levels.

**If the interviewer asks:**
- *Why heaps?* We only ever need the best price on each side, in O(log n).
- *Time priority at the same price?* Add a sequence number as a tiebreak in the heap entry (or use `map<price, deque<order>>`).
- *Cancel an order?* Switch to `map<price, ...>` with an id → location index, or lazy deletion in the heap.

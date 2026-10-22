## C21 Stock Prediction
**Problem in one line:** For each queried day, return the nearest day (1-indexed) with a strictly smaller price; ties go to the earlier day, and no such day returns -1.

**Key idea:** Precompute the nearest strictly smaller index to the left and to the right of every day with a monotonic stack, then answer each query in O(1).

**Step by step:**
1. `nearestSmaller(prices, lookLeft=true)`: scan left → right; pop while `prices[top] >= prices[i]`; the top (if any) is the answer for i; push i.
2. Same scan right → left for the right side.
3. Per query: convert to 0-indexed; out of range → -1.
4. Pick whichever side is closer; equal distance → the left one; neither exists → -1. Convert back to 1-indexed.

**Worked example:** prices = `[5, 6, 8, 4, 9, 10, 8, 3, 6, 4]`, query day 6 (price 10)
- Left: nearest smaller is day 5 (price 9), distance 1.
- Right: nearest smaller is day 7 (price 8), distance 1.
- Tie → the earlier day: **5**.

Query day 8 (price 3): nothing smaller on either side → **-1**.

**Complexity:** O(n + q) time, O(n) space.

**Edge cases / traps:**
- "Strictly smaller": pop on `>=`, not `>`. An equal price is not an answer.
- Ties go to the left (the smaller day number).
- Day out of range (0, negative, > n) → -1.
- Days are 1-indexed in and out.

**If the interviewer asks:**
- *Why is the stack O(n)?* Each index is pushed and popped at most once.
- *Brute force?* Expand outward from the day, O(n) per query, which is too slow for 1e5 queries.
- *Online updates to prices?* Use a segment tree of minimums and binary-search outward, O(log n) per query.

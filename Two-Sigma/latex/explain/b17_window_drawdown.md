## B17 Window Drawdown
**Problem in one line:** For every window of length k, return its max drawdown (largest `p[a] - p[b]` with a < b inside the window).

**Key idea:** Summarise a run of prices as (max, min, best). Two runs in time order combine as `best = max(L.best, R.best, L.max - R.min)`. That combine is associative, so a two-stack queue gives every window's summary in O(1) amortised.

**Step by step:**
1. `single(p) = (p, p, 0)`; `combine(earlier, later)` as above.
2. Back stack: push new prices; each slot caches `combine(slot below, me)`.
3. To pop the oldest: if the front stack is empty, pour the back stack into it (each slot caches `combine(me, slot below)`), then pop the front top.
4. Window summary = `combine(front.top, back.top)` (or whichever is non-empty).
5. Push each price; once i ≥ k pop one; once the window is full, record `summary().best`.

**Worked example:** `[1, 9, 6, 7, 5, 8]`, k = 3

| Window | Biggest drop | Answer |
|---|---|---|
| 1 9 6 | 9→6 | 3 |
| 9 6 7 | 9→6 | 3 |
| 6 7 5 | 7→5 | 2 |
| 7 5 8 | 7→5 | 2 |

→ `[3, 3, 2, 2]`

**Complexity:** O(n) amortised time, O(k) space. (Segment tree with the same combine: O(n log n).)

**Edge cases / traps:**
- A monotonic deque doesn't work: in `[9, 1, 20, 18]` the window max is 20 but the best drop is 9→1.
- The order inside `combine` matters: the earlier run's max minus the later run's min.
- k = 1 → all zeros; k = n → same as A01.

**If the interviewer asks:**
- *Why does the two-stack queue work?* Each element moves from back to front once, and the cached prefix summaries make every query 2 lookups.
- *Simpler acceptable answer?* A segment tree storing (max, min, best) per node, with a range query per window.
- *Brute force?* Run A01 on each window: O(n·k).

## C29 Linear Interpolator
**Problem in one line:** Given points sorted by x and unsorted query x's inside `[x1, xn]`, return the linearly interpolated y for each query.

**Key idea:** Binary search each query for the last known x that is `<=` it (clamped so it has a right neighbour), then apply `y1 + (x − x1)·(y2 − y1)/(x2 − x1)` in `double`, because the product can need 64+ bits.

**Step by step:**
1. `findSegment(xs, x)`: binary search over `[0, n − 2]` for the largest i with `xs[i] <= x`. Searching only up to `n − 2` means a query equal to `xn` lands in the last segment instead of falling off the end.
2. `interpolateOnSegment`: if `x` equals `x1` or `x2`, return that y directly. Otherwise convert `x − x1`, `y2 − y1` and `x2 − x1` to `double` (all exact, at most 2^32) and return `y1 + dx * rise / run`.
3. `interpolate`: one lookup per query, answers kept in query order.

**Worked example:** points `(0,0) (10,100) (20,0)`, queries `0 5 10 15 20`

| x | segment i | (x1,y1)–(x2,y2) | y |
|---|---|---|---|
| 0 | 0 | (0,0)–(10,100) | exact match → 0 |
| 5 | 0 | (0,0)–(10,100) | 0 + 5·100/10 = 50 |
| 10 | 1 | (10,100)–(20,0) | exact match → 100 |
| 15 | 1 | (10,100)–(20,0) | 100 + 5·(−100)/10 = 50 |
| 20 | 1 (clamped) | (10,100)–(20,0) | exact match → 0 |

Output: `0.000000 50.000000 100.000000 50.000000 0.000000`.

**Complexity:** O((n + q) log n) time, O(q) extra space for the answers.

**Edge cases / traps:**
- Overflow: `x − x1` and `y2 − y1` each reach 2^32, so their product reaches 2^64. That breaks `int` **and** `long long`. Use `double` (or `__int128` for the numerator).
- `x == xn`: `upper_bound − 1` gives `n − 1`, and `i + 1` is then out of bounds. Clamp to `n − 2`.
- Queries are not sorted, so a single two-pointer sweep needs sorting them first (keep their original indices).
- Exact match: return the stored y. `y1 + dx·rise/run` already gives it exactly, but `y1 + slope·dx` can be off by a rounding error.
- Tiny negative results print as `-0.000000` unless you clamp (the driver does).

**If the interviewer asks:**
- *Queries arrive sorted?* Walk one pointer along the segments: O(n + q), no binary search.
- *How precise is double here?* About 16 significant digits. With |y| near 2^31 that leaves 6–7 decimals, so the last printed digit can wobble. Exact: keep `num = y1·run + dx·rise` in `__int128` and divide once.
- *Queries outside `[x1, xn]`?* Ask: clamp to the end values, or extrapolate with the first/last segment.
- *Many updates to the points?* Keep them in a `std::map<x, y>`; `upper_bound` then gives the right neighbour and `prev` the left one, O(log n) each.

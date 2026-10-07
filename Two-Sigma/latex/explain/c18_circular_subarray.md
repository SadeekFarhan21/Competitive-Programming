## C18 Circular Subarray
**Problem in one line:** Largest sum of a non-empty contiguous subarray in a circular array (it may wrap around the end).

**Key idea:** The best subarray either doesn't wrap (normal Kadane max) or wraps. A wrapping subarray is the whole array minus a middle piece, so make the removed piece as small as possible: `total − (Kadane min)`. If every number is negative, the wrap case would be empty, so return the Kadane max.

**Step by step:**
1. One pass: keep `total`, a running Kadane max (`maxEndingHere`, `bestMax`) and a running Kadane min (`minEndingHere`, `bestMin`).
2. Each step: `maxEndingHere = max(maxEndingHere + x, x)` (extend or restart), same with `min` for the minimum.
3. If `bestMax < 0`, everything is negative → return `bestMax`.
4. Otherwise return `max(bestMax, total − bestMin)`.

**Worked example:** `[5, −3, 5]`

| x | total | maxEndingHere | bestMax | minEndingHere | bestMin |
|---|---|---|---|---|---|
| 5 | 5 | 5 | 5 | 5 | 5 |
| −3 | 2 | 2 | 5 | −3 | −3 |
| 5 | 7 | 7 | 7 | 2 | −3 |

No wrap: 7. Wrap: `7 − (−3) = 10` (the subarray `5, 5` going around the end). Answer **10**.

**Complexity:** O(n) time, O(1) space.

**Edge cases / traps:**
- All negative (`[−3, −2, −3]` → −2): without the special case you'd return `total − total = 0`, an empty subarray.
- Single element, zeros.
- Values near INT_MAX: use `long long` for the sums.

**If the interviewer asks:**
- *Why does total − min give the best wrap?* The wrapped subarray's complement is one contiguous middle block; minimising that block maximises what's left.
- *Can you return the indices?* Track where the current run started whenever you restart, for both the max and the min run.
- *Without the "use each element once" rule?* Then it's not well defined (you could loop forever), so the rule is what makes the complement trick valid.

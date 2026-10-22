## C27 Nearest Rook
**Problem in one line:** For each queried point, find the nearest other point on the same x or same y line (Manhattan distance, ties → smallest name), or `NONE`.

**Key idea:** Group points into vertical lines (same x) and horizontal lines (same y), each sorted by (position, name). On a line, only three candidates can win: another point at the same position (distance 0), the nearest position below, and the nearest position above. Binary search finds them. Sorting by name within a position means the first entry at any position has the smallest name, which handles the tie-break.

**Step by step:**
1. Build `byX[x] = [(y, name, index)]` and `byY[y] = [(x, name, index)]`, and sort each line by (position, name).
2. For a query point `self` at position c on a line:
   - `[sameStart, sameEnd)` = the entries at position c. The first one that isn't `self` is a distance-0 candidate.
   - If `sameStart` isn't the beginning, the previous entry's position `below` is the nearest lower position. Jump to the start of that run for the smallest name.
   - If `sameEnd` isn't the end, it is the nearest higher position, and already the smallest name there.
3. `Best::consider(dist, name)` keeps the smaller distance, then the smaller name.
4. Search both lines; no candidate → `NONE`.

**Worked example:** points a(1,1), b(1,4), c(5,1).
- Query a: line x=1 has [a@1, b@4] → b at distance 3. Line y=1 has [a@1, c@5] → c at distance 4. Answer **b**.
- Query b: line x=1 → a at distance 3; line y=4 has only b. Answer **a**.
- Query c: line y=1 → a at distance 4; line x=5 has only c. Answer **a**.

**Complexity:** O(n log n) to build, O(log n) per query, O(n) space.

**Edge cases / traps:**
- The query point itself never counts, but another point at the same coordinate counts at distance 0.
- Ties: the smallest name among all candidates on both lines.
- For the lower neighbour, the entry just before the run is the largest name at that position: jump to the start of the run.
- Coordinates up to 1e9: compute distances in `long long`.

**If the interviewer asks:**
- *Why not scan the whole line?* With one long line (all points sharing x), that's O(n) per query, so O(nq) overall.
- *Points can move or be added?* Use an ordered `set` per line instead of a sorted vector: O(log n) inserts and erases.
- *Queen moves (diagonals too)?* Add lines keyed by `x − y` and `x + y`, and use the same search on each.

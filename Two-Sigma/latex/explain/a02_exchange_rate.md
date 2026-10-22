## A02 Exchange Rate
**Problem in one line:** Best conversion rate from `src` to `dst` through a directed rate table, using each currency at most once.

**Key idea:** Currencies are nodes and rates are edges, and a path's rate is the product of its edges. With n ≤ 10 and simple paths only, try every path with DFS and backtracking (mark visited on the way in, unmark on the way out) and keep the maximum product.

**Step by step:**
1. Find the indices of `src` and `dst`. If either is unknown, return −1.
2. If `src == dst`, return 1.0.
3. `visited[src] = true`, then `searchPaths(src, dst, 1.0)`.
4. In `searchPaths`: if at `dst`, update `best`. Otherwise for each unvisited `next` with `rate > 0`, mark it, recurse with `rateSoFar * rate`, then unmark it.
5. `best` starts at −1, so an unreachable `dst` returns −1.

**Worked example:** currencies `USD, CAD, EUR, CNY`, USD → CNY.

| Path | Product |
|---|---|
| USD → CNY | 6.49 |
| USD → CAD → CNY | 1.3 × 5.5 = 7.15 |
| USD → EUR → CNY | 1 × 7.3 = 7.3 |
| USD → CAD → EUR → CNY | 1.3 × 0.9 × 7.3 = **8.541** |

Answer **8.541**. The longest path wins, which is why a "fewest hops" search would be wrong.

**Complexity:** O(n!) paths in the worst case, fine for n ≤ 10. Recursion depth O(n).

**Edge cases / traps:**
- Check unknown names before `src == dst` (an unknown name equal to itself still returns −1).
- `rate ≤ 0` means no edge.
- The diagonal entries (`rate[i][i] = 1`) never matter, because `visited` blocks them.
- Print with 6 decimals; that's done in the driver.

**If the interviewer asks:**
- *Why not Dijkstra?* Maximising a product = maximising a sum of logs. Rates > 1 give positive weights, which Dijkstra can't handle, and a cycle with product > 1 is arbitrage, so the best rate is unbounded without the simple-path rule.
- *Detect arbitrage?* Run Bellman-Ford on `−log(rate)`: a negative cycle is an arbitrage loop.
- *Bigger n?* Bitmask DP over `(visited set, current node)` is O(2ⁿ · n²), which handles n ≈ 20.

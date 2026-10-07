## B14 Tree MIS (pairwise strangers)
**Problem in one line:** On a tree of n people, pick the most people such that no two picked people are connected by an edge.

**Key idea:** Tree DP with two states per node: `take[u] = 1 + Σ skip[child]` and `skip[u] = Σ max(take[child], skip[child])`. The answer is `max(take[root], skip[root])`.

**Step by step:**
1. Build the adjacency list from the edges.
2. BFS from node 0, recording each node's parent and the visit order.
3. Initialise `take = 1`, `skip = 0` for every node.
4. Walk the order backwards (skipping the root): fold each child into its parent with the two formulas.
5. Return `max(take[0], skip[0])`.

**Worked example:** n = 5, edges (0,1) (0,2) (1,3) (1,4)
- Leaves 2, 3, 4: take = 1, skip = 0.
- Node 1 (children 3, 4): take = 1 + 0 + 0 = 1; skip = 1 + 1 = 2.
- Node 0 (children 1, 2): take = 1 + skip1 + skip2 = 1 + 2 + 0 = 3; skip = max(1,2) + max(1,0) = 3.
- Answer **3** (e.g. {2, 3, 4}).

**Complexity:** O(n) time and space.

**Edge cases / traps:**
- n = 1 → 1.
- Greedy "take the root" is wrong (a root with two children that each have two leaves).
- A path of 1e5 nodes: recursive DFS can overflow the stack, so use BFS order.
- Edges are undirected, so track parent/visited to avoid walking back up.

**If the interviewer asks:**
- *Not a tree?* Maximum independent set is NP-hard. For ≤ ~40 nodes use bitmask / branch-and-bound (A10); for bipartite graphs MIS = n − maximum matching (Kőnig); otherwise use heuristics.
- *Return the actual set?* Walk down from the root: take u if `take[u] > skip[u]` and its parent wasn't taken; otherwise skip it.
- *Weighted people?* Replace the 1 in `take[u]` with the person's weight.

## A07 Sewer: Tree Partition
**Problem in one line:** Given a tree as a parent array with node values, cut one edge to minimise |sum(part A) − sum(part B)|.

**Key idea:** Cutting the edge above node c leaves c's subtree (sum `sub[c]`) and the rest (`total - sub[c]`), so the difference is `|total - 2·sub[c]|`. Compute all subtree sums once.

**Step by step:**
1. Build `children` from `parent`; the root is the node with parent −1.
2. BFS from the root to get an order where every parent comes before its children.
3. Walk that order backwards (skipping the root): `sub[parent[node]] += sub[node]`.
4. `total = sub[root]`; the answer = min over non-root nodes of `|total - 2·sub[node]|`.

**Worked example:** parent = `[-1,0,0,1,1,2]`, values = `[1,2,2,1,1,1]`
- Subtree sums: node 3 = 1, 4 = 1, 5 = 1, 1 = 2+1+1 = 4, 2 = 2+1 = 3, 0 = 1+4+3 = 8.
- Cuts: node 1 → |8 − 8| = **0**; node 2 → |8 − 6| = 2; leaves → |8 − 2| = 6.
- Answer **0**: {1,3,4} vs {0,2,5}, both summing to 4.

**Complexity:** O(n) time and space.

**Edge cases / traps:**
- The root can be any index, and parents can have bigger ids than their children: don't assume `parent[i] < i`.
- Only non-root nodes are valid cuts (n ≥ 2).
- Values can be negative: use `long long` and `llabs`.
- A path of 1e5 nodes overflows recursion: use iterative BFS plus reverse order.

**If the interviewer asks:**
- *Why reverse BFS order works:* every node appears after its parent, so going backwards finishes children first.
- *Cut two edges into three parts?* Use Euler-tour times to test ancestor relations; O(n²) over pairs, or smarter with sets of subtree sums.
- *Recursive version?* Fine for shallow trees; mention the stack-depth risk.

## A03 Friend Chain
**Problem in one line:** Edges `[from, to, company]`; inside each company friendship is transitive. Return the product of ids in the largest friend group (tie → larger product).

**Key idea:** A friend chain is a connected component, so use union-find with one DSU per company, because the same person in two companies is counted separately. Ids go up to 1e9, so the DSU keeps its parents in a hash map. Then compute (size, product) for every component and keep the best.

**Step by step:**
1. `dsuByCompany[company].unite(from, to)` for every edge. `find` creates a person on first sight, so a self-edge just registers them.
2. For each company, copy the list of people (because `find` modifies the map), then group by root and accumulate `size += 1` and `product *= id`.
3. Keep the component with the largest size; on a tie, the larger product.
4. Return its product (0 if there were no edges).

**Worked example:** `[1,2,7], [2,3,7], [3,4,7]` → company 7: unite(1,2), unite(2,3), unite(3,4) → one component {1, 2, 3, 4}, size 4, product 1·2·3·4 = **24**.

**Complexity:** O(m · α) for the unions plus O(people) for the grouping. O(people) space.

**Edge cases / traps:**
- Separate DSU per company: `[1,2,A], [2,3,B]` is two groups of size 2, not one of size 3.
- On a size tie, the larger product wins.
- Self-edge `[a, a, c]` → a alone (size 1).
- Duplicate edges are harmless.
- Products need `long long` (the answer fits).
- Empty input → 0.

**If the interviewer asks:**
- *Why union-find over BFS?* Both work. DSU handles a stream of edges incrementally and needs no adjacency lists.
- *Complexity of find?* With path compression (here, path halving) it's nearly O(1) amortised. Adding union by size makes it O(α(n)).
- *What if the product overflows?* Return it modulo something, compare by the sum of logs, or use big integers.

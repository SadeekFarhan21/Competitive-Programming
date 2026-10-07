## A10 Friends Invitation
**Problem in one line:** Given conflicting pairs, invite as many people as possible with no conflicting pair both invited (at most 30 people).

**Key idea:** This is the maximum independent set problem, which is NP-hard in general, but 30 people is small enough to search. Store each person's conflicts as a bitmask and recurse on `alive` (people not yet decided). A person with ≤ 1 alive conflicts can always be taken. Otherwise branch on the person with the most conflicts: either skip them, or take them and delete their neighbours.

**Step by step:**
1. Compress ids to `0..n−1` in order of first appearance.
2. `adj[u] |= bit(v)` and `adj[v] |= bit(u)` for each pair. Ignore `(a, a)`.
3. `largestIndependentSet(alive)`:
   - if `alive` is empty, return 0;
   - scan alive people; if someone has degree ≤ 1 among alive, return `1 + solve(alive − them − their neighbour)`;
   - otherwise pick the max-degree person v and return `max(solve(alive − v), 1 + solve(alive − v − adj[v]))`.
4. Start with `alive = everyone`.

**Worked example:** `(1,2), (2,3), (3,4)` is the path 1–2–3–4 (ids 0..3).
- alive = {1,2,3,4}: person 1 has degree 1 → take 1, remove 1 and 2.
- alive = {3,4}: person 3 has degree 1 → take 3, remove 3 and 4.
- alive = {} → stop. Answer **2** (invite 1 and 3).

**Complexity:** exponential in the worst case, but the degree ≤ 1 rule and high-degree branching keep it fast for n ≤ 30. O(n) recursion depth.

**Edge cases / traps:**
- People are only the ids that appear in pairs; empty input → 0.
- Ids can be any int, including negative → compress with a map.
- Duplicate or reversed pairs are fine with OR-ing bits.
- Use 64-bit masks (`1ULL << v`), not `1 << v`.

**If the interviewer asks:**
- *Why is taking a degree-≤1 vertex safe?* Any optimal set containing its neighbour can swap the neighbour for it without breaking anything.
- *If the graph is a tree?* A simple take/skip tree DP in O(n) (see B14).
- *Bipartite graph?* MIS = n − maximum matching (Kőnig's theorem).
- *n = 100?* Exact is hopeless in general; use heuristics or branch-and-bound with good bounds.

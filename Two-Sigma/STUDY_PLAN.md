# Two Sigma prep: 29 problems, two rounds

## Schedule

Finish every **a** problem, then every **b**, then every **c**. Inside each group, alternate between the
lowest and the highest number left: a01, a13, a02, a12, a03, a11, …

| Phase | Order | Time |
|---|---|---|
| 1. Most asked | a01 → a13 → a02 → a12 → a03 → a11 → a04 → a10 → a05 → a09 → a06 → a08 → a07 | 5 h |
| 2. Also reported | b14 → b17 → b15 → b16 | 1.5 h |
| 3. Rest of the kit, if time is left | c18 → c29 → c19 → c28 → c20 → c27 → c21 → c26 → c22 → c25 → c23 → c24 | as much as you have |

Round 1: learn each problem. Read the key idea and the solution, close it, write it from memory, run `./run.sh <id>`.

Round 2: run `./new_round.sh a`, then solve the a problems again in the same order, from blank, with a timer and no notes.
Then `./new_round.sh b` for the b problems. Targets: 15 min for a ★, 25 min for ★★, 35 min for ★★★.

🔁 marks a problem to revisit before round 2.

Take a 10-minute break between phases. Anything you miss in round 2 goes on a list for round 3.

## How to run the day

**Round 1 (learn).** Go in the order below. For each problem:
1. Read the statement and its **Rules** block. Most failures come from a rule you skipped.
2. Say the approach and its complexity out loud before you code, the way you would to an interviewer.
3. Code it in `problems/`, then run the CPH-NG testcases and `./run.sh <id>` (the stress test).
4. Stuck for 25 min? Read the **Key idea** line for it below. Still stuck at 40 min? Read `solutions/`,
   close it, then write it again from memory.
5. Write one line in the log at the bottom: what tripped you up.

**Round 2 (prove it).** Run `./new_round.sh`. It saves round 1 to `attempts/<time>/` and resets every
file to a blank stub. Then solve everything again **from blank, timed, without notes**. Targets: 15 min for
a ★, 25 min for ★★, 35 min for ★★★. Anything over target or failing goes on a list for round 3.

To redo one problem or one block: `./new_round.sh a10` or `./new_round.sh a`.

42 solves in one day is a lot. If you run short, the 🔥 problems are the most interview-shaped: do those
twice first.

---

## Phase 1: most asked (a)

| # | Problem | ★ | Key idea |
|---|---|---|---|
| 1 | **a01 Max Drawdown** 🔥 | ★ | One pass: keep the running max (peak so far); answer = max over i of `peak − prices[i]`. Same shape as "best time to buy and sell stock" with the sign flipped. Follow-ups: return the (peak, trough) indices; percentage drawdown `(peak − p) / peak`. |
| 2 | **a13 Malloc** | ★★★ | Implicit free list inside `mem`: header `[capacity, isFree]`, next chunk = `h + 2 + mem[h]`. malloc = first fit, split only if leftover > 2. free = walk from 0 remembering the previous header, mark free, merge with the next chunk if it is free, then the previous one into this one. Exact addresses are tested, so follow the rules to the letter. |
| 3 | **a02 Exchange Rate** | ★★ | n ≤ 10 and simple paths only → DFS with backtracking (`visited` on/off), multiply rates, keep the max. Check unknown names first (→ −1), then src == dst (→ 1.0). Know why Dijkstra/Bellman-Ford fail here: a product cycle > 1 is arbitrage, so "best" is unbounded without the simple-path rule. |
| 4 | **a12 Data Compression** | ★★★ | Huffman coding: min-heap of (freq, node), merge the two smallest until one is left, assign 0/1 down the tree, decode by walking the tree. Edge cases: empty string, a single distinct character (give it the code `"0"`), and bytes like `'\0'` and ≥ 128. |
| 5 | **a03 Friend Chain** 🔁 | ★★ | Union-find, **one per company** (`unordered_map<company, DSU>`), DSU over a hash map since ids go up to 1e9. Per component track (size, product). Pick the largest size; on a tie, the largest product. |
| 6 | **a11 Merge Stream** 🔥 | ★★★ | K-way merge. Decode each stream to absolute values as it arrives (keep the last absolute value per stream across calls). Keep a deque per stream and a min-heap of `(head timestamp, stream index)` holding **only the heads**. Output delta = value − last output value. Push a stream into the heap only when its deque goes from empty to non-empty. |
| 7 | **a04 Map Equivalence** | ★★ | Label the regions of A and of B with flood fill (**iterative**, since 700×700 recursion can overflow the stack). Region r of A matches iff all its cells carry the same B label s **and** `size(r) == size(s)`. |
| 8 | **a10 Friends Invitation** | ★★★ | Maximum independent set, ≤ 30 people → bitmask search. Store adjacency as `uint64_t` masks. Recurse on an `alive` mask: a vertex with degree ≤ 1 can always be taken greedily; otherwise branch on the max-degree vertex (skip it / take it and delete its neighbours). |
| 9 | **a05 Orderbook** 🔥 | ★★ | Max-heap of buys, min-heap of sells. Match while the top crosses, push the remainder back. Amounts in `long long`, mod only at the end. |
| 10 | **a09 HashMap from scratch** 🔥 | ★★ | `vector<Node*>` buckets, each a singly linked list. put = find-and-update, else push at head and `++size`; if `size > 0.75·buckets` double and **rehash every node with the new modulus** (copying by index is the classic bug). remove with a `Node**` so head/middle/tail are one case. Talk: hash quality (mix bits), chaining vs open addressing (tombstones on delete), O(1) average vs O(n) all-collide worst case. |
| 11 | **a06 Code Compilation** 🔥 | ★★ | Kahn's topological sort for start times: `start[v] = max(start[v], finish[u])` when you relax an edge; fewer processed than exist → cycle → `{}`. Then sweep: put a start and a finish event at each codebase's times, walk the distinct times in order, apply the events, and emit `"<next − cur>,<running names>"` while something is running. |
| 12 | **a08 IPO Allocation** 🔥 | ★★ | One global sort by (price desc, timestamp asc, id asc), then walk price groups. Per group: a deque of (bidder, still wanted); pop front, give 1 share, push back if it still wants more; stop when the supply hits 0. A single bidder is just k = 1. Anyone with 0 shares → answer, sorted. Follow-up for huge supply: hand out `min(remaining need)` to everyone per round instead of 1 at a time. |
| 13 | **a07 Sewer (Tree Partition)** 🔥 | ★★ | Parent array → children lists (the root is whoever has −1, not necessarily index 0). Subtree sums in postorder; a cut above node c gives `abs(total − 2·sub[c])`, for every non-root c. Do it iteratively: BFS order, then add each node into its parent walking that order backwards. |

## Phase 2: also reported (b)

| # | Problem | ★ | Key idea |
|---|---|---|---|
| 14 | **b14 Tree MIS (pairwise strangers)** | ★★ | Tree DP: `take[u] = 1 + Σ skip[c]`, `skip[u] = Σ max(take[c], skip[c])`; answer `max(take[root], skip[root])`. Iterative: BFS order from 0 with parents, then fold children into parents walking it backwards. Follow-up: general graph is NP-hard → bitmask search for small n (that is a10), Kőnig (n − max matching) for bipartite. |
| 15 | **b17 Window Drawdown** | ★★★ | Follow-up to a01. A monotonic deque is **not** enough: a drop depends on order inside the window. Summarise a run as `(max, min, best)`; merging L then R gives `best = max(L.best, R.best, L.max − R.min)`. That merge is associative, so use a segment tree (O(n log n)) or a two-stack queue whose slots cache the running merge (O(n) amortised). |
| 16 | **b15 In-Memory DB** 🔥 | ★★ | Pure parsing. Column names sit at token 4, 6, 8, …; WHERE triples `col op val` start at token 5, step 4. Scan rows, AND the conditions. Unknown table or column → `{}`. |
| 17 | **b16 Huffman, exact bits** 🔥 | ★★ | Same as a12 but the bit string is checked. Heap of `(freq, key, node)` where an internal node's key is the smallest char in its subtree; pop x then y, x goes left (`0`). One distinct char → `"0"`. Ask the interviewer for the tie-break rule first: it decides the exact output. |

## Phase 3: rest of the kit (c)

| # | Problem | ★ | Key idea |
|---|---|---|---|
| 18 | **c18 Circular Subarray** | ★ | Kadane twice: best max subarray `M` and best min subarray `m`. Answer `max(M, total − m)`, except when everything is negative, where the answer is `M`. |
| 19 | **c29 Linear Interpolator** | ★ | Binary search the last known x `<=` the query, searching only `[0, n−2]` so x = xn still has a right neighbour. Exact match → return y. Else `y1 + (x−x1)(y2−y1)/(x2−x1)` in `double`: the product reaches 2^64 and overflows `long long`. |
| 20 | **c19 Group Transactions** | ★ | Count with a hash map, sort with a comparator: count desc, then name asc. |
| 21 | **c28 Vacuum Cleaner** 🔥 | ★★★ | Classic "robot room cleaner". Invent coordinates: start = (0,0). DFS: clean, try 4 directions; if a move succeeds recurse, then **move back the opposite way**. Put walls in `visited` too so you never bump them twice. Each tree edge costs 2 moves, so you stay under budget. |
| 22 | **c20 Multiply Strings** | ★★ | Grade-school multiplication: `d[i+j+1] += a[i]*b[j]`, carry into `d[i+j]`. Strip the sign first. Edge cases: leading zeros, `0 * -5` must print `0`, never `-0`. |
| 23 | **c27 Nearest Rook** | ★★★ | Group points by x and by y; sort each line by (coord, name). For a query, binary search its coord on both lines. Candidates: same coord but not itself (distance 0), the nearest lower coord (take the **smallest name** in that run), the nearest higher coord. Ties go to the smaller name. |
| 24 | **c21 Stock Prediction** | ★★ | Monotonic stack twice: nearest strictly smaller to the left and to the right (pop while `>=`). Pick the nearer one, the left one on a tie. Out-of-range day → −1. |
| 25 | **c26 Correct Brackets** | ★★★ | Prefix balances `bal[0..n]`. The total must be ±1 (otherwise 0). If total = −1 you insert `(` at p: need `bal[j] ≥ 0` for j ≤ p and `bal[j]+1 ≥ 0` for j ≥ p. If +1 you insert `)`: `bal[j] ≥ 0` for j ≤ p and `bal[j]−1 ≥ 0` for j ≥ p. A suffix-min array makes it O(n). |
| 26 | **c22 Two-Level Cache** 🔥 | ★★ | First write one `LRU` class: `list<pair<k,v>>` + `unordered_map<k, iterator>`, with `splice` to move to front. `put` returns the evicted pair. Chain: L1 eviction → L2 put → L2 eviction → store. `put` must remove the key from L2 (the levels are exclusive). The store changes **only** on an L2 eviction or `flush`. |
| 27 | **c25 Top Events** 🔥 | ★★ | `unordered_map key→count` + `set<pair<-count, key>>`. On update, erase the old pair and insert the new one. Top K = the first K of the set. |
| 28 | **c23 Order Book Replay** 🔥 | ★★ | `orders: id → (side, price, remaining)`; `map<price, qty, greater<>> bids` and `map<price, qty> asks`, erasing a level when it hits 0. Trades arrive in time order, so keep prefix sums of `price*qty` (`long double`) and `qty`; answer VWAP with `lower_bound`/`upper_bound`. |
| 29 | **c24 Tick Aggregator** 🔥 | ★★ | Per symbol keep the max ts; drop a tick if `ts < max − 500`. Accumulator per (symbol, `ts / duration`): open = smallest ts (update on strict `<`, so the first arrival wins ties), close = largest ts (update on `>=`, so the last arrival wins), high, low, sum, count. |

---

## Patterns to have cold before the interview

- **Union-find** with path compression (a03)
- **BFS/DFS flood fill**, iterative (a04), and **backtracking DFS** (a02, c28)
- **Topological sort**, Kahn's algorithm (a06)
- **Kadane** (c18), **running max** (a01) and **monotonic stack** (c21)
- **Tree DP from a parent array**, subtree sums (a07)
- **Sort once, group, simulate** with a deque round-robin (a08)
- **Heaps**: two-heap matching (a05), k-way merge (a11), Huffman (a12)
- **Hash map from scratch**: buckets + chaining + rehash on resize (a09)
- **Tree DP** take/skip (b14)
- **LRU cache**: `list` + `unordered_map` + `splice` (c22). Be able to write it in under 10 minutes.
- **Ordered structures**: `map` with `greater<>`, `set<pair<>>` as a mutable priority queue (c23, c25)
- **Prefix sums + binary search** over time (c23) or position (c26), segment lookup (c29)
- **Big-number arithmetic** on strings (c20)

## Interview habits these problems test

- Read the Rules for tie-breaks and empty input **before** coding. Ask about them out loud in the real interview.
- Choose `long long` by default when values multiply or add up (a03, a05, c23).
- Implementation rounds care about clean classes: small helpers, clear state, no globals.
- Say the complexity before you write code, then test the example and one edge case by hand.

## Log

| Problem | R1 time | R1 note | R2 time | R2 note |
|---|---|---|---|---|
| a01 | | | | |
| a13 | | | | |
| a02 | | | | |
| a12 | | | | |
| a03 | | 🔁 revisit: solved (3016/3016), redo DSU with size + product kept in `unite` | | |
| a11 | | | | |
| a04 | | | | |
| a10 | | | | |
| a05 | | | | |
| a09 | | | | |
| a06 | | | | |
| a08 | | | | |
| a07 | | | | |
| b14 | | | | |
| b17 | | | | |
| b15 | | | | |
| b16 | | | | |
| c18 | | | | |
| c29 | | | | |
| c19 | | | | |
| c28 | | | | |
| c20 | | | | |
| c27 | | | | |
| c21 | | | | |
| c26 | | | | |
| c22 | | | | |
| c25 | | | | |
| c23 | | | | |
| c24 | | | | |

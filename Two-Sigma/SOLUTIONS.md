# Two Sigma kit: solutions explained

One section per problem, grouped by how often it is reported, easiest first inside each group.
The code is in `solutions/<name>.cpp`; each file starts with the same numbered key ideas.

## Most asked

- [A01 Maximum Drawdown](#a01-maximum-drawdown) — `solutions/a01_max_drawdown.cpp`
- [A02 Exchange Rate](#lc3-exchange-rate) — `solutions/a02_exchange_rate.cpp`
- [A03 Friend Chain](#lc4-friend-chain) — `solutions/a03_friend_chain.cpp`
- [A04 Map Equivalence (Image Matching)](#lc7-map-equivalence-image-matching) — `solutions/a04_map_equivalence.cpp`
- [A05 Orderbook](#a05-orderbook) — `solutions/a05_orderbook.cpp`
- [A06 Code Compilation](#a06-code-compilation) — `solutions/a06_code_compilation.cpp`
- [A07 Sewer: Tree Partition](#a07-sewer-tree-partition) — `solutions/a07_tree_partition.cpp`
- [A08 Shares (IPO Allocation)](#a08-shares-ipo-allocation) — `solutions/a08_ipo_allocation.cpp`
- [A09 HashMap from Scratch](#a09-hashmap-from-scratch) — `solutions/a09_hashmap.cpp`
- [A10 Friends Invitation](#lc5-friends-invitation) — `solutions/a10_friends_invitation.cpp`
- [A11 Merge Stream](#impl1-merge-stream) — `solutions/a11_merge_stream.cpp`
- [A12 Data Compression](#impl2-data-compression) — `solutions/a12_data_compression.cpp`
- [A13 Malloc](#impl4-malloc) — `solutions/a13_malloc.cpp`

## Also reported

- [B14 Tree MIS (pairwise strangers)](#b14-tree-mis-pairwise-strangers) — `solutions/b14_tree_mis.cpp`
- [B15 In-Memory DB](#impl8-in-memory-db) — `solutions/b15_in_memory_db.cpp`
- [B16 Huffman Encode / Decode (exact tie-breaking)](#impl9-huffman-encode--decode-exact-tie-breaking) — `solutions/b16_huffman_exact.cpp`
- [B17 Window Drawdown](#b17-window-drawdown) — `solutions/b17_window_drawdown.cpp`

## Rest of the kit

- [C18 Circular Subarray](#lc1-circular-subarray) — `solutions/c18_circular_subarray.cpp`
- [C19 Group Transactions](#lc6-group-transactions) — `solutions/c19_group_transactions.cpp`
- [C20 Multiply Strings](#lc8-multiply-strings) — `solutions/c20_multiply_strings.cpp`
- [C21 Stock Prediction](#c21-stock-prediction) — `solutions/c21_stock_prediction.cpp`
- [C22 Two-Level Cache](#impl3-two-level-cache) — `solutions/c22_two_level_cache.cpp`
- [C23 Order Book Replay](#impl5-order-book-replay) — `solutions/c23_order_book_replay.cpp`
- [C24 Real-Time Tick Aggregator](#impl6-real-time-tick-aggregator) — `solutions/c24_tick_aggregator.cpp`
- [C25 Top Events (top-K stream)](#impl7-top-events-top-k-stream) — `solutions/c25_top_events.cpp`
- [C26 Correct Brackets](#lc2-correct-brackets) — `solutions/c26_correct_brackets.cpp`
- [C27 Nearest Rook](#lc9-nearest-rook) — `solutions/c27_nearest_rook.cpp`
- [C28 Vacuum Cleaner](#c28-vacuum-cleaner) — `solutions/c28_vacuum_cleaner.cpp`
- [C29 Linear Interpolator](#c29-linear-interpolator) — `solutions/c29_linear_interpolator.cpp`

---

### A01 Maximum Drawdown
**Problem in one line:** Return the largest peak-to-trough drop `prices[i] - prices[j]` with i < j, or 0 if prices never fall.

**Key idea:** Keep the highest price seen so far; each day's drop from that peak is a candidate. One pass.

**Step by step:**
1. `peakSoFar = -inf`, `worstDrop = 0`.
2. For each price: `peakSoFar = max(peakSoFar, price)`, then `worstDrop = max(worstDrop, peakSoFar - price)`.
3. Return `worstDrop`.

**Worked example:** `[1, 9, 6, 7, 5, 8]`

| price | peakSoFar | drop | worstDrop |
|---|---|---|---|
| 1 | 1 | 0 | 0 |
| 9 | 9 | 0 | 0 |
| 6 | 9 | 3 | 3 |
| 7 | 9 | 2 | 3 |
| 5 | 9 | 4 | **4** |
| 8 | 9 | 1 | 4 |

**Complexity:** O(n) time, O(1) space.

**Edge cases / traps:**
- The peak must come before the trough: `[1, 10]` → 0, not 9.
- Empty or a single price → 0. Rising prices → 0. Equal prices are not a drop.
- Update the peak before computing the drop (or start the answer at 0); either way, today vs today is 0.

**If the interviewer asks:**
- *Return the dates too?* Track the peak's index; when the best improves, save (peakIdx, i). Use `if (p > peak) {...} else if (peak - p > best) {...}`.
- *Percentage drawdown?* `(peak - p) / peak`, same pass, but the winning pair can differ from the absolute version.
- *Streaming?* This loop is already online: it reports the answer so far after each price.
- *Every window of length k?* See B17.

---

### A02 Exchange Rate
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

---

### A03 Friend Chain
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

---

### A04 Map Equivalence (Image Matching)
**Problem in one line:** Two same-size 0/1 grids; count land regions that are exactly the same set of cells in both.

**Key idea:** Flood-fill both grids so every land cell gets a region id. A region r of A matches if all its cells fall in one region s of B and both have the same size. Equal size means s has no extra cells outside r. Use an explicit stack, because a 700 × 700 region would overflow the recursion stack.

**Step by step:**
1. `labelRegions(grid)` gives each cell a region id, or −1 for water, using an iterative DFS that labels a cell when it is pushed.
2. One pass over the cells:
   - count `sizeB[regionB]`;
   - for an A-land cell in region r: `sizeA[r]++`;
   - record `partner[r] = regionB` on the first cell; if a later cell disagrees (another B region, or water = −1), set it to MIXED.
3. Count the r with `partner[r] ≥ 0` and `sizeA[r] == sizeB[partner[r]]`.

**Worked example:** grid1 = `[111, 100, 100]`, grid2 = `[111, 100, 101]`.
- A has one region r0 = {(0,0),(0,1),(0,2),(1,0),(2,0)}, size 5.
- B has s0 = the same 5 cells, plus s1 = {(2,2)}.
- Every cell of r0 is in s0 → partner = s0; sizes 5 = 5 → match.
- Answer **1** (s1 has no partner).

With grid1 = `[111, 101, 100]`, A's region also contains (1,2), which is water in B → MIXED → answer **0**.

**Complexity:** O(n · m) time and space.

**Edge cases / traps:**
- A region of A that is only part of a bigger B region does not match: the size check catches it.
- A B region that is part of a bigger A region doesn't match either: that A region touches water or another region in B, so it's MIXED.
- 4-directional connectivity only.
- Empty grids → 0.
- Recursive DFS can overflow on big grids.

**If the interviewer asks:**
- *Without labelling B?* Flood-fill A's region and check each cell is 1 in B, then flood-fill B from one of those cells and compare sizes. It's the same complexity, but more code.
- *Union-find instead?* Yes: label with a DSU per grid, then compare the same way.
- *Shape match anywhere (translation allowed)?* Normalise each region's cells relative to its top-left cell and compare the sets with hashing.

---

### A05 Orderbook
**Problem in one line:** Process buy/sell orders in sequence, matching crossing prices, and return the total amount left in the backlog (mod 1e9+7).

**Key idea:** Max-heap of buys, min-heap of sells. An incoming order trades against the best opposite order while the prices cross, then any remainder rests in its own heap.

**Step by step:**
1. `buys` = max-heap on price, `sells` = min-heap on price; entries are `(price, amount)`.
2. Buy order: while amount > 0 and best sell price <= buy price, pop it, trade `min(amounts)`, push the sell's remainder back if it isn't used up (`buyFromSells`; a sell order uses `sellToBuys` the same way).
3. Sell order: same, against the best buy while best buy price >= sell price.
4. Push whatever is left of the incoming order into its own heap.
5. Sum all remaining amounts, taking `% MOD` as you add.

**Worked example:** orders = `[[10,5,buy],[15,2,sell],[25,1,sell],[30,4,buy]]`

| Order | What happens | Buys | Sells |
|---|---|---|---|
| buy 5 @10 | no sells | (10,5) | — |
| sell 2 @15 | best buy 10 < 15, no cross | (10,5) | (15,2) |
| sell 1 @25 | no cross | (10,5) | (15,2),(25,1) |
| buy 4 @30 | eats 2 @15, then 1 @25, 1 left rests | (30,1),(10,5) | — |

Backlog = 1 + 5 = **6**.

**Complexity:** O(n log n) time, O(n) space.

**Edge cases / traps:**
- Amounts up to 1e9 and add up: use `long long`; mod only when summing.
- Crossing includes equality (`<=` for buys, `>=` for sells).
- A partly used resting order must be pushed back with its remainder.
- An incoming order may sweep many price levels.

**If the interviewer asks:**
- *Why heaps?* We only ever need the best price on each side, in O(log n).
- *Time priority at the same price?* Add a sequence number as a tiebreak in the heap entry (or use `map<price, deque<order>>`).
- *Cancel an order?* Switch to `map<price, ...>` with an id → location index, or lazy deletion in the heap.

---

### A06 Code Compilation
**Problem in one line:** Given compile times and dependencies, with unlimited parallel workers, output the build as time slices `"<duration>,<names running>"`.

**Key idea:** A topological sort (Kahn) gives each codebase's start = latest finish of its dependencies. Then sweep the start/finish times: between two consecutive event times the running set is fixed, so each gap is one slice.

**Step by step:**
1. Count unfinished dependencies (`waitingOn`) and build `dependents[d]`.
2. Queue every codebase with 0 dependencies. Pop u: `finish = start[u] + time[u]`; for each dependent v, `start[v] = max(start[v], finish)` and decrement its count; if it hits 0, queue it.
3. If fewer than n were processed → cycle → return `{}`.
4. Collect event times (every start and finish). Walk them in order: remove whoever finishes now, add whoever starts now.
5. If something is running, emit `(nextTime - now)` plus the running names.

**Worked example:** times A1 B3 C2 D2 E4, deps B←A, C←A, D←B,C, E←A,C
- Starts: A0, B1, C1, E3 (after C ends at 3), D4 (after B ends at 4). Finishes: A1, B4, C3, E7, D6.
- Event times: 0,1,3,4,6,7.

| Gap | Running | Slice |
|---|---|---|
| 0–1 | A | `1,A` |
| 1–3 | B, C | `2,B,C` |
| 3–4 | B, E | `1,B,E` |
| 4–6 | D, E | `2,D,E` |
| 6–7 | E | `1,E` |

**Complexity:** O((n + m) log n) time with ordered maps, O(n + m) space plus output.

**Edge cases / traps:**
- Cycle (including self-dependency) → `{}`.
- Empty input → `{}` (no slices).
- Wait for the SLOWEST dependency (max of finishes), not the first.
- At an event time, one codebase can finish exactly as another starts; both changes happen before you emit the next slice.
- A key in `deps` may map to an empty set.

**If the interviewer asks:**
- *Total build time?* The max finish time (critical path length).
- *Limited to k workers?* It becomes a scheduling problem (NP-hard in general); simulate with a ready queue plus a min-heap of running finish times, using a priority rule such as longest remaining path first.
- *Why Kahn instead of DFS?* It detects cycles for free (processed < n) and naturally relaxes start times in dependency order.

---

### A07 Sewer: Tree Partition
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

---

### A08 Shares (IPO Allocation)
**Problem in one line:** Allocate a limited share supply by price groups (highest first), round-robin by timestamp inside a tied group, and return the ids that got nothing.

**Key idea:** One global sort (price desc, time asc, id asc) puts each price group in a contiguous block already in round-robin order; a queue gives one share per turn.

**Step by step:**
1. Copy and sort the bids by (price desc, timestamp asc, id asc).
2. Find each block of bids with the same price (`groupEnd`), then hand it out with `allocateGroup`.
3. Queue `(index, shares wanted)` for the block. While supply > 0 and the queue isn't empty: pop the front, give 1 share, push it back if it still wants more.
4. Bidders in the block with 0 received → `gotNothing`.
5. Move to the next block; at the end, sort `gotNothing`.

**Worked example:** total 3, bids `[1,5,5,0] [2,7,8,1] [3,7,1,5] [4,10,2,2]`
- Sorted: 4 (price 10), 2 (7, t1), 3 (7, t5), 1 (5).
- Price 10: bidder 4 gets 2 → 1 share left.
- Price 7: queue [2, 3]; bidder 2 gets 1 → supply 0. Bidder 3 gets nothing.
- Price 5: no supply; bidder 1 gets nothing.
- Answer **[1, 3]**.

**Complexity:** O(n log n + totalShares) time, O(n) space.

**Edge cases / traps:**
- Sort the group by timestamp BEFORE the round-robin (the global sort does it).
- Supply can run out mid-pass: later bidders in that pass get nothing.
- Equal timestamps → order by id.
- No supply → everyone is unallocated; empty bids → empty answer.

**If the interviewer asks:**
- *Why is one global sort enough?* Groups are contiguous after sorting by price, and within a group they're already in timestamp order.
- *Supply of 1e9?* Hand out whole rounds at once: with k active and smallest remaining need m, if supply ≥ m·k give everyone m; otherwise give ⌊supply/k⌋ each and 1 more to the first (supply mod k).
- *Return each bidder's allocation instead?* Keep `received` per bidder and output it.

---

### A09 HashMap from Scratch

**Problem in one line:** Implement `put` / `get` / `remove` / `size` for a `long long → long long` map without any standard hash or tree container. Use separate chaining, and double the bucket count when the load goes over 0.75.

**Key idea:** An array of buckets, each a singly linked list of `(key, value)` nodes. When the load factor passes 0.75, double the array and re-insert every node using the new modulus, because a key's bucket depends on the bucket count.

**Step by step:**
1. Start with 16 null bucket heads. `bucketOf(key, n)` = mixed hash % n, or always 0 in bad-hash mode.
2. `put`: walk the bucket. If the key is found, overwrite the value and return (no resize). Otherwise push a new node at the head, `count++`, and if `count * 4 > buckets * 3`, rehash into double the buckets.
3. `rehash(newN)`: for every node in every old chain, compute `bucketOf(key, newN)` and move the node to the head of that new chain. Then swap the arrays.
4. `get`: walk the bucket and return the value or nullopt.
5. `remove`: walk with `Node** link` (the address of the pointer to the current node). On a match, `*link = node->next`, delete the node, `count--`. Head, middle and tail removal all use the same code.
6. The destructor frees every chain. Copying is deleted so no node is freed twice.

**Worked example:** the resize threshold.

| After inserting key # | count | buckets | count·4 > buckets·3 ? |
|---|---|---|---|
| 12 | 12 | 16 | 48 > 48 → no |
| 13 | 13 | 16 → **32** | 52 > 48 → yes, rehash |
| update key 12 | 13 | 32 | (update never resizes) |

After the rehash, key 5 might move from bucket 5 to bucket 21. `get(5)` must still find it, which is why you re-insert instead of copying by index.

**Complexity:** O(1) average for put/get/remove. O(n) worst case when every key collides (bad-hash mode). A resize is O(n) but doubles the size, so it's O(1) amortized. Memory O(n + buckets).

**Edge cases / traps:**
- Copying old bucket i to new bucket i on resize: lookups then miss keys whose bucket changed. This is the classic bug.
- Updating an existing key must not change size or trigger a resize.
- `remove` never shrinks the table.
- Negative keys: casting to `uint64_t` before hashing avoids a negative `%` result.
- Removing the head of a chain (easy to break with a "previous node" pointer).
- Memory: free the nodes in the destructor. `HashMap(true)` must still be correct with every key in one chain.

**If the interviewer asks:**
- *Chaining vs open addressing?* Open addressing (linear probing) is more cache-friendly with no per-node allocation, but it needs a lower load factor. Deletion is harder because you need tombstones, or back-shifting with linear probing; otherwise a probe chain breaks.
- *Hash function choice?* `key % n` with a power-of-two n uses only the low bits, so patterned keys (multiples of 1024) collide. Mix the bits first (splitmix/murmur finalizer) or use a prime bucket count.
- *Worst case O(n) per lookup?* Turn long chains into balanced trees (Java 8 does this) or use a randomised/keyed hash so attackers can't force collisions.
- *Generic keys?* Template on `K, V, Hash = std::hash<K>, Eq = std::equal_to<K>`. Everything else stays the same.

---

### A10 Friends Invitation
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

---

### A11 Merge Stream
**Problem in one line:** Merge N timestamp-sorted, delta-encoded streams (fed in batches) into one stream in global timestamp order, re-delta-encoded against the previous output.

**Key idea:** Decode every element to its absolute value as it arrives and queue it per stream. A min-heap holds only each stream's head `(timestamp, stream index)`, so the smallest head pops first, ties go to the lower index, and order within a stream is automatic.

**Step by step:**
1. State:
   - `lastValueInStream[i]`: the running absolute value per stream.
   - `lastValueReturned`: the absolute value of the last element output.
   - `queuedPerStream[i]`: a `deque<Decoded{timestamp, value}>`.
   - `heads`: a min-heap of `StreamHead{timestamp, streamIndex}`.
2. `mergeStreams`: resize if this call has more streams, so new streams start at 0. For each stream, note `wasEmpty`, then for each element do `lastValueInStream[i] += data` and push `{timestamp, value}`.
3. If the queue was empty before this call, `pushHeadIfAny(i)`. If it wasn't empty, its head is already in `heads`.
4. `getNextElement`: empty `heads` → `nullopt`. Otherwise pop the head, take that stream's front `Decoded`, pop it, and `pushHeadIfAny(stream)` so its next element becomes the head.
5. Return `{value - lastValueReturned, timestamp}` (subtract in int64, cast to int32), then set `lastValueReturned = value`.
6. Comparator `PopsLater`: `a` pops after `b` if it has a later timestamp, or the same timestamp and a higher stream index. `priority_queue` puts the "largest" on top, so the comparator is written backwards.

**Worked example:** stream 0 = `[(5,t1), (3,t4)]`, stream 1 = `[(10,t2), (-4,t3)]` (data, timestamp)

| Step | What happens | State / output |
|---|---|---|
| decode s0 | 5, then 5+3 = 8 | `queuedPerStream[0] = [{1,5}, {4,8}]`, `heads` gets `{1, s0}` |
| decode s1 | 10, then 10−4 = 6 | `queuedPerStream[1] = [{2,10}, {3,6}]`, `heads` gets `{2, s1}` |
| next() | pop `(1,0)` → 5, push `(4,0)` | `5−0 = 5 @1` |
| next() | pop `(2,1)` → 10, push `(3,1)` | `10−5 = 5 @2` |
| next() | pop `(3,1)` → 6, s1 now empty | `6−10 = −4 @3` |
| next() | pop `(4,0)` → 8 | `8−6 = 2 @4` |
| next() | heap empty | `nullopt` |

**Complexity:** O(log N) per element in and out. Memory O(elements not yet returned).

**Edge cases / traps:**
- `lastValueInStream` and `lastValueReturned` persist across calls. Never reset them.
- Unreturned elements stay queued when `mergeStreams` is called again.
- A later call can have more streams. Resize, and start new streams from 0.
- Equal timestamps: the lower stream index first, then the original order within the stream. Pushing only heads gives you both for free.
- Without the `wasEmpty` check, a stream's head goes into the heap twice.
- The comparator direction: `priority_queue` is a max-heap, so return true when `a` should pop LATER. Subtract in int64 before casting to int32.

**If the interviewer asks:**
- *Why not push every element into the heap?* It costs O(log total) instead of O(log N), and ties within a stream would need a sequence number.
- *Why copy into deques?* The caller's vectors may not outlive the call, and you must not modify them.
- *Memory bound?* Only unreturned elements are stored. Streaming consumers keep it small.
- *Many streams, few elements each?* The heap is still at most N, and empty streams cost nothing.

---

### A12 Data Compression
**Problem in one line:** Implement `encode(s)` → a '0'/'1' string of minimum possible length using a prefix-free per-character code, and `decode` back to `s`.

**Key idea:** Huffman coding. Repeatedly merge the two rarest nodes into a parent. Each character's code is its root-to-leaf path, which is prefix-free because only leaves hold characters, and it is provably the shortest total length.

**Step by step:**
1. Reset state. Empty input → `""`.
2. Count frequencies in `freq[256]`, indexed by `unsigned char` so bytes ≥ 128 and `'\0'` work.
3. Push a leaf for each byte that appears into a min-heap of `(frequency, node index)`.
4. If there is only one leaf: create a dummy root with that leaf on the left, so its code is `"0"`.
5. Otherwise: pop two, create a parent (left = first, right = second) with the summed frequency, push it back, and repeat until one node is left (the root).
6. DFS from the root, building the path (`'0'` left, `'1'` right). At a leaf, store `codes[ch] = path`.
7. `encode` concatenates `codes[c]`. `decode` walks the tree bit by bit and resets to the root after each leaf.

**Worked example:** `"aabbbc"`, so a:2, b:3, c:1 (leaves get indices a=0, b=1, c=2)

| Heap before | Pop | New node |
|---|---|---|
| (1,c) (2,a) (3,b) | c, a | (3, n3) = {left c, right a} |
| (3,b) (3,n3) | b, n3 | root = {left b, right n3} |

Codes: b = `0`, c = `10`, a = `11`. `encode("aabbbc") = 11 11 0 0 0 10`, which is 9 bits, the minimum.

**Complexity:** encode O(n + k log k) for k distinct bytes. decode O(number of bits). Space O(k) for the tree plus the output.

**Edge cases / traps:**
- `encode("") == ""` and `decode("") == ""`.
- With a single distinct char, each copy costs exactly 1 bit. A one-node tree would otherwise give it an empty code.
- Bytes `'\0'` and ≥ 128: index by `unsigned char`, never by a signed `char`.
- Clear the codebook between calls. `decode` uses the tree from the most recent `encode`.

**If the interviewer asks:**
- *Why is decoding unambiguous?* No code is a prefix of another, because characters sit only at leaves.
- *Why is it optimal?* The two rarest symbols can always be siblings at the deepest level (exchange argument). Merging them and recursing keeps that optimal.
- *How does decode know the tree?* In practice you send the frequency table or the code lengths (canonical Huffman) as a header.
- *Deterministic output?* Fix a tie-break in the heap, e.g. `(freq, smallest char)`. That is b16.

---

### A13 Malloc
**Problem in one line:** Simulate `malloc` and `free` over an int array, keeping all bookkeeping inside the array itself, with first-fit, splitting and coalescing, and exact addresses checked.

**Key idea:** An implicit free list. Each chunk starts with a 2-cell header `[capacity, isFree]`, and the next chunk's header is at `h + 2 + capacity`. Walking from 0 visits every chunk in address order.

**Step by step:**
1. Constructor: one free chunk, `mem[0] = n - 2`, `mem[1] = 1`.
2. `malloc(size)`: if `size <= 0` → -1. Walk the headers from 0 and take the first free chunk with `capacity >= size`.
3. If `leftover = capacity - size > 2`, split: write a new free header at `h + 2 + size` with capacity `leftover - 2`, and set `mem[h] = size`. Otherwise keep the whole chunk.
4. Mark it used and return `h + 2`.
5. `free(ptr)`: walk from 0 until `h + 2 == ptr`, remembering `prev`. Mark it free.
6. If the next chunk is free, `mem[h] += 2 + capacity(next)`. Then, if `prev` is free, `mem[prev] += 2 + capacity(h)`.

**Worked example:** n = 20

| Op | Result | Chunks (header: cap, state) |
|---|---|---|
| start | | 0: 18 free |
| malloc(5) | 2 | 0: 5 used, 7: 11 free |
| malloc(3) | 9 | 0: 5 used, 7: 3 used, 12: 6 free |
| free(2) | | 0: 5 free, 7: 3 used, 12: 6 free |
| free(9) | | 7 absorbs 12 → 7: 11 free, then 0 absorbs 7 → 0: 18 free |

**Complexity:** O(number of chunks) per malloc or free. No extra memory beyond `mem`.

**Edge cases / traps:**
- Split only when leftover > 2. A leftover of exactly 2 would be a header with 0 payload, so hand out the whole chunk.
- Merge next first, then previous, so one `free` can join three chunks into one.
- Return `-1` for `size <= 0` or when nothing fits.
- Never touch payload cells. The tests write into them and check they stay unchanged.
- Exact addresses are tested, so first fit means scanning from address 0 every time.

**If the interviewer asks:**
- *Why walk from 0 in free?* To find the previous chunk. A footer (boundary tag) at the end of each chunk would make finding the previous chunk O(1).
- *Faster malloc?* An explicit free list (linked through free payloads), or segregated lists by size class.
- *First fit vs best fit?* First fit is fast and simple. Best fit causes less fragmentation but needs a full scan or a sorted structure.
- *Alignment?* Round `size` up to the alignment, e.g. 8 bytes, before searching.

---

### B14 Tree MIS (pairwise strangers)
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

---

### B15 In-Memory DB

**Problem in one line:** Execute pre-tokenized `CREATE TABLE`, `INSERT INTO` and `SELECT ... WHERE (... AND ...)` statements over integer columns and return the indices of matching rows.

**Key idea:** The statement shapes are fixed, so you don't need a real parser. Read tokens at known positions. A table is a map from column name to index plus a vector of rows. SELECT resolves each condition to `(column index, op, value)` once, then scans the rows.

**Step by step:**
1. `execute` dispatches on `tokens[0]`.
2. `readList(tokens, 4)` reads tokens 4, 6, 8, … up to `)`, which skips the `,` separators. CREATE uses it for column names and INSERT for values.
3. CREATE: `columnIndex[name] = position`, stored under `tokens[2]`.
4. INSERT: an unknown table is ignored. Otherwise push the parsed values as a new row, whose row number is its position in the vector.
5. SELECT: an unknown table → `{}`. If `tokens[3] == "WHERE"`, read the conditions at i = 5, 9, 13, …: `tokens[i]` is the column, `[i+1]` the op, `[i+2]` the value. An unknown column → `{}`.
6. Scan the rows and keep a row only if every condition holds (`holds(cell, op, value)`). Return the row indices in ascending order.

**Worked example:**
```
CREATE TABLE t ( x , y )
INSERT INTO t ( 1 , 5 )      -> row 0
INSERT INTO t ( 3 , 2 )      -> row 1
INSERT INTO t ( 3 , 9 )      -> row 2
SELECT FROM t WHERE ( x = 3 AND y > 4 )
```
| row | x = 3 | y > 4 | keep |
|---|---|---|---|
| 0 (1,5) | no | – | no |
| 1 (3,2) | yes | no | no |
| 2 (3,9) | yes | yes | **yes** |

Result: `[2]`. `SELECT FROM t` with no WHERE → `[0, 1, 2]`.

**Complexity:** CREATE/INSERT O(columns). SELECT O(rows × conditions). Memory O(total cells).

**Edge cases / traps:**
- An unknown table, or a WHERE on an unknown column → `{}`. Don't crash.
- The same column can appear in several conditions (`x > 1 AND x < 5`).
- Values can be negative. Parse them with `stoll`, not by checking for digits.
- Each table has its own row numbering, starting at 0.
- Off-by-one in the WHERE loop: the step is 4 (`col op val AND`), not 3.

**If the interviewer asks:**
- *Comma-less variant `create table t ( c1 c2 c3 )` (lowercase, no commas)?* Collect every token between `(` and `)` that isn't `,`. Lower-case the keywords before dispatching. Then both formats work.
- *Faster SELECT on `=`?* Keep an index per column (value → row list, or a sorted map for ranges). Then intersect, starting from the most selective condition.
- *OR and parentheses?* Parse into an expression tree with recursive descent (`expr := term (OR term)*`, `term := factor (AND factor)*`) and evaluate it per row.
- *Invalid values (e.g. `INSERT ... ( abc )`)?* Validate before `stoll`, then reject the statement or return an error code. Decide that up front and say it out loud.

---

### B16 Huffman Encode / Decode (exact tie-breaking)

**Problem in one line:** Build a Huffman tree with fixed tie-break rules, encode a string to exact `0`/`1` bits, and decode it back.

**Key idea:** A min-heap on `(frequency, key)`, where an internal node's key is the smallest character in its subtree. That pair fully decides which nodes merge and which side each goes on, so every bit is deterministic. The first node popped goes left (`0`).

**Step by step:**
1. Count the frequency of each byte. Each distinct byte becomes a leaf node, pushed as `(freq, char, index)`.
2. While more than one node is in the heap: pop x, then pop y. Create a parent with `freq = x + y`, `key = min(x.key, y.key)`, left = x and right = y. Push the parent.
3. The last node left is the root.
4. DFS from the root, appending `0` going left and `1` going right. At a leaf, the path is that character's code. If the root is itself a leaf (one distinct character), the code is `"0"`.
5. encode = concatenate the codes. decode = walk the tree bit by bit; at a leaf, output its character and restart from the root.

**Worked example:** `"aabbbc"` → a:2, b:3, c:1

| Heap (freq,key) | Pop x | Pop y | New node |
|---|---|---|---|
| (1,c) (2,a) (3,b) | (1,c) | (2,a) | (3,a): left c, right a |
| (3,a)* (3,b) | (3,a)* | (3,b) | root: left = node*, right = b |

Codes: c = `00`, a = `01`, b = `1`. encode = `01 01 1 1 1 00` = `010111100`.

**Complexity:** O(n + k log k) to build, with k distinct characters (k ≤ 256). Encode and decode are O(length of output).

**Edge cases / traps:**
- Empty string → `""`. `decode("")` → `""`.
- One distinct character: each copy is `"0"`, and decode turns every `0` back into that character. The tree walk can't handle this (the root is a leaf), so special-case it.
- Ties: compare `(freq, key)`. An internal node's key is the min of its children's keys, not, say, its creation order.
- Left/right: the first node popped goes on the `0` side.
- Treat bytes as `unsigned char` so characters ≥ 128 don't index negatively.
- `decode` uses the tree from the most recent `encode`.

**If the interviewer asks:**
- **Ask first:** what's the tie-break rule for equal frequencies, and which child gets 0? It decides the exact output, so clarify before coding.
- *Why is decoding unambiguous?* Characters sit only at leaves, so no code is a prefix of another. The first leaf you reach is the only match.
- *Why is Huffman optimal?* The two rarest symbols can always be siblings at the deepest level, and merging them reduces the problem to a smaller instance (greedy exchange argument).
- *Shipping the code to a decoder?* Send the frequencies, or use canonical Huffman and send only the code lengths.

---

### B17 Window Drawdown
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

---

### C18 Circular Subarray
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

---

### C19 Group Transactions
**Problem in one line:** Count each item and return `"name count"` sorted by count descending, then name ascending.

**Key idea:** Count with a hash map, copy into a vector, and sort with a two-key comparator.

**Step by step:**
1. `count[item]++` for every transaction.
2. Copy the map into a `vector<pair<string, int>>`.
3. Sort: higher count first; on equal count, smaller name first.
4. Build `name + " " + to_string(count)`.

**Worked example:** `notebook, notebook, mouse, keyboard, mouse` → counts notebook 2, mouse 2, keyboard 1 → sorted: **`mouse 2`, `notebook 2`, `keyboard 1`** (mouse before notebook on the tie).

**Complexity:** O(n + k log k) time for n transactions and k distinct items, O(k) space.

**Edge cases / traps:**
- Empty input → empty result.
- Names compare with plain `std::string` ordering, case-sensitive (`"B" < "a"`).
- Exactly one space in the output.
- You can't sort an `unordered_map` directly: copy it to a vector first.

**If the interviewer asks:**
- *Only the top k items?* A size-k heap gives O(n + k' log k), or use `partial_sort`.
- *Streaming input with live top-k?* A hash map plus an ordered `set<pair<−count, name>>`, updated on each event (see c25).
- *Very large data?* Count in chunks or shards, then merge the counts.

---

### C20 Multiply Strings
**Problem in one line:** Multiply two big signed integers given as strings, with no big-number library.

**Key idea:** Do grade-school multiplication into an array of `n + m` digits. `a[i] × b[j]` belongs at position `i + j + 1`, and its carry goes to `i + j`. Handle the sign separately and strip leading zeros at the end.

**Step by step:**
1. If a string starts with `-`, flip `negative` and drop the `-`. Do this for both.
2. `digits` has size `n + m`, all zeros.
3. For i from right to left, for j from right to left: `sum = digits[i+j+1] + a[i]·b[j]`; `digits[i+j+1] = sum % 10`; `digits[i+j] += sum / 10`.
4. Skip leading zeros. If nothing is left, return `"0"`. Otherwise add `-` if negative.

**Worked example:** `−123 × 456` → negative = true, multiply `123 × 456`:
- 3 × 6 = 18 → position 5 = 8, carry 1 to position 4; … continue for all 9 digit pairs.
- digits end as `[0, 5, 6, 0, 8, 8]` → strip the leading 0 → `56088`.
- Answer **`−56088`**.

**Complexity:** O(n · m) time, O(n + m) space.

**Edge cases / traps:**
- Leading zeros in the input (`"007"`, `"−000"`) are handled by the final strip.
- A zero result must be `"0"`, never `"−0"`: return before adding the sign.
- `digits[i+j]` can briefly hold more than 9; it's normalised when position i + j is processed later (or it's the top digit, which can't exceed 9).
- Inputs of up to 5000 digits → 25M digit products, fine.

**If the interviewer asks:**
- *Faster?* Karatsuba runs in O(n^1.585); FFT/NTT multiplication runs in O(n log n).
- *Why n + m digits?* The product of an n-digit and an m-digit number has at most n + m digits.
- *Addition or subtraction?* The same right-to-left carry idea; subtraction needs borrows and a comparison to pick the sign.

---

### C21 Stock Prediction
**Problem in one line:** For each queried day, return the nearest day (1-indexed) with a strictly smaller price; ties go to the earlier day, and no such day returns -1.

**Key idea:** Precompute the nearest strictly smaller index to the left and to the right of every day with a monotonic stack, then answer each query in O(1).

**Step by step:**
1. `nearestSmaller(prices, lookLeft=true)`: scan left → right; pop while `prices[top] >= prices[i]`; the top (if any) is the answer for i; push i.
2. Same scan right → left for the right side.
3. Per query: convert to 0-indexed; out of range → -1.
4. Pick whichever side is closer; equal distance → the left one; neither exists → -1. Convert back to 1-indexed.

**Worked example:** prices = `[5, 6, 8, 4, 9, 10, 8, 3, 6, 4]`, query day 6 (price 10)
- Left: nearest smaller is day 5 (price 9), distance 1.
- Right: nearest smaller is day 7 (price 8), distance 1.
- Tie → the earlier day: **5**.

Query day 8 (price 3): nothing smaller on either side → **-1**.

**Complexity:** O(n + q) time, O(n) space.

**Edge cases / traps:**
- "Strictly smaller": pop on `>=`, not `>`. An equal price is not an answer.
- Ties go to the left (the smaller day number).
- Day out of range (0, negative, > n) → -1.
- Days are 1-indexed in and out.

**If the interviewer asks:**
- *Why is the stack O(n)?* Each index is pushed and popped at most once.
- *Brute force?* Expand outward from the day, O(n) per query, which is too slow for 1e5 queries.
- *Online updates to prices?* Use a segment tree of minimums and binary-search outward, O(log n) per query.

---

### C22 Two-Level Cache
**Problem in one line:** Build L1 and L2 LRU caches in front of a backing store. L1 evictions go to L2, L2 evictions go to the store, and the two levels never hold the same key.

**Key idea:** Write one `LRU` class whose `put` returns the evicted entry. Then every insert into L1 goes through one helper that pushes evictions down: L1 → L2 → store.

**Step by step:**
1. `LRU`: `list<pair<key,value>>` with the most recent at the front, plus `unordered_map<key, list iterator>`. `get` and `put` splice the node to the front. `put` returns `items.back()` when over capacity. `erase` removes a key.
2. `insertL1(k, v)`: `l1.put`. If something was evicted, `l2.put` it. If that evicts, write it to `store`.
3. `get(k)`:
   - L1 hit → return its value (already made most recent).
   - L2 hit → `l2.erase(k)`, then `insertL1`.
   - Store hit → `insertL1`.
   - Otherwise → `-1`.
4. `put(k, v)`: `l2.erase(k)` (exclusive levels), then `insertL1(k, v)`.
5. `flush`: copy every L1 and L2 entry into the store. Both levels keep their contents.

**Worked example:** L1 capacity 1, L2 capacity 1, store `{}`

| Op | L1 | L2 | store |
|---|---|---|---|
| put(1,10) | [1] | [] | {} |
| put(2,20) | [2] | [1] | {} |
| put(3,30) | [3] | [2] | {1:10} |
| get(1) → 10 | [1] | [3] | {1:10, 2:20} |

On `get(1)`, key 1 is found in the store and inserted into L1. L1 evicts 3 into L2, and L2 evicts 2 into the store.

**Complexity:** O(1) average per get/put. flush is O(L1 + L2). Space O(L1 + L2).

**Edge cases / traps:**
- `put` on a key that is in L2 must remove it from L2, or a stale copy stays there.
- The store changes **only** on an L2 eviction or `flush`. A plain `put` doesn't write through.
- A miss that isn't in the store returns -1 and caches nothing.
- An L2 hit is promoted to L1 and removed from L2, and the promotion may cascade evictions.
- `splice` keeps iterators valid, so the map entries stay correct.

**If the interviewer asks:**
- *Why list + hash map?* The list gives O(1) reorder and evict, and the map gives O(1) lookup of the node.
- *Write-through vs write-back?* This is write-back: dirty data reaches the store only on eviction or flush, which is faster but can lose data on a crash.
- *Thread safety?* Wrap each operation in one mutex, or shard by key with a lock per shard.
- *Inclusive vs exclusive levels?* Exclusive gives more total capacity. Inclusive makes L1 eviction trivial.

---

### C23 Order Book Replay
**Problem in one line:** Replay ADD / CANCEL / TRADE events to maintain bid and ask levels, and answer best bid, best ask and VWAP over a time window of trades.

**Key idea:** Keep a map of live orders and two sorted `price → total qty` maps, so the best price is always `begin()`. Trades arrive in time order, so prefix sums plus binary search answer VWAP in O(log T).

**Step by step:**
1. ADD: store the order and add its quantity at its side's price level.
2. CANCEL: if the order is known, subtract its remaining quantity from its level and erase it.
3. TRADE: if the order is known, `filled = min(event qty, remaining)`. Reduce its level (at its **resting** price), and the order, removing it at 0. Record the trade at the **event's** price.
4. `changeLevel`: `level += delta`, and erase the level when it reaches 0.
5. `bestBid` is `bids.begin()` (sorted with `greater<>`), and `bestAsk` is `asks.begin()`.
6. VWAP(a, b): `lo = lower_bound(a)` and `hi = upper_bound(b)` on the trade timestamps. The answer is `(PV[hi] − PV[lo]) / (Q[hi] − Q[lo])`, or 0 if there's no quantity.

**Worked example:**

| Event | Bids | Asks | Trades |
|---|---|---|---|
| ADD a BUY 100×5 | 100:5 | | |
| ADD b SELL 102×3 | 100:5 | 102:3 | |
| ADD c BUY 101×2 | 101:2, 100:5 | 102:3 | |
| TRADE c @101×2 t=3 | 100:5 | 102:3 | (3, 101, 2) |
| TRADE a @99×1 t=5 | 100:4 | 102:3 | (5, 99, 1) |

Best bid = 100, best ask = 102. VWAP(0, 10) = (101·2 + 99·1) / 3 = 100.333333.

**Complexity:** O(log P) per event, where P is the number of price levels. O(log T) per VWAP query. Space O(orders + levels + trades).

**Edge cases / traps:**
- Ignore a CANCEL or TRADE for an unknown or already-gone id, and record no trade for it.
- A TRADE fills at most the remaining quantity.
- The book level uses the order's resting price, while VWAP uses the event's price.
- Erase empty levels, or a level with quantity 0 shows up as the best price.
- No trades in the window → 0.0. Use `long double` for the price × qty sums.

**If the interviewer asks:**
- *Why `map` and not a heap?* Levels need update and erase by price, and a heap can't erase an arbitrary element cheaply.
- *Trades out of time order?* Use a Fenwick tree or segment tree indexed by compressed timestamp.
- *Per-order FIFO at each level?* Store a `list` of order ids per price level (price-time priority).
- *Floating-point error?* Keep `price*qty` sums in integers (`__int128`) and divide once at the end.

---

### C24 Real-Time Tick Aggregator

**Problem in one line:** Ingest (symbol, price, ts) ticks that may arrive late and answer open/high/low/close/vwap for fixed-length time bars.

**Key idea:** Never store ticks. Keep one running accumulator per (symbol, ts / duration). Decide open and close by timestamp, not by arrival order, and drop ticks that are more than 500 ms behind the newest accepted tick for that symbol.

**Step by step:**
1. `maxTs[symbol]` = newest accepted timestamp. A new symbol just records it. Otherwise drop the tick if `ts < maxTs - 500`, else `maxTs = max(maxTs, ts)`.
2. Find the accumulator `bars[symbol][ts / duration]` (created on first use).
3. `ts < firstTs` (strict) → this tick becomes open. Strict means that on a tie the first arrival keeps open.
4. `ts >= lastTs` → this tick becomes close. `>=` means that on a tie the last arrival wins close.
5. Update high, low, sum and count.
6. `getBar(sym, t)`: look up bar `t / duration`. If it's missing, return nullopt. Otherwise return open, high, low, close and `sum / count`.

**Worked example:** duration = 1000.

| Tick | maxTs before | Accepted? | Bar 1 after |
|---|---|---|---|
| A 10 @1200 | – | yes | open 10, close 10, high 10, low 10 |
| A 12 @1900 | 1200 | yes | close 12 (1900 ≥ 1200), high 12 |
| A 11 @1500 | 1900 | yes (1500 ≥ 1400) | open/close unchanged, sum 33, count 3 |
| A 9 @1300 | 1900 | **no** (1300 < 1400) | unchanged |

`BAR A 1000` → open 10, high 12, low 10, close 12, vwap 11.

**Complexity:** O(1) average per tick and per query (hash lookups). Memory is O(number of non-empty bars).

**Edge cases / traps:**
- `ts == maxTs - 500` is still accepted. Only strictly older ticks are dropped.
- A dropped tick changes nothing, including `maxTs`.
- The late check is per symbol, not global.
- Out-of-order ticks inside a bar: open is the smallest ts and close the largest ts, not the first and last to arrive.
- The tie rules are first arrival for open (strict `<`) and last arrival for close (`>=`).
- `getBar` with an unaligned `t` means the bar containing `t`.
- Unknown symbol or empty bar → nullopt.
- Prices can be negative, so initialise high/low to ±1e18, not 0.

**If the interviewer asks:**
- *Real volumes?* Store `sum(price·volume)` and `sum(volume)`; vwap is their ratio.
- *Memory grows forever?* Bars older than `maxTs - 500 - duration` can never change, so emit them and evict them.
- *Many readers and one writer?* Lock per symbol, or shard symbols across threads.
- *Why a hash map of bars and not a vector?* Timestamps are sparse and unbounded, so most bar indices would be empty.

---

### C25 Top Events (top-K stream)

**Problem in one line:** Receive `(key, newAbsoluteCount)` updates and, on demand, return the K keys with the highest counts (ties broken by key ascending).

**Key idea:** An ordered `set` of `(-count, key)` is a priority queue you can update: erase the old pair, insert the new one. The negation makes the set's natural order "count descending, then key ascending", which is exactly the required order.

**Step by step:**
1. `counts`: hash map key → current count. You need it to find the old pair to erase.
2. `consume(key, c)`: if the key exists, erase `(-old, key)` from `ranked` and set `counts[key] = c`. Otherwise just record it. Then insert `(-c, key)`.
3. `getTopK()`: walk `ranked` from the beginning and take up to K keys.

**Worked example:** K = 2.

| Call | ranked after |
|---|---|
| a 5 | (-5,a) |
| b 7 | (-7,b) (-5,a) |
| c 5 | (-7,b) (-5,a) (-5,c) |
| TOP | **b a** (a beats c on the tie) |
| c 9 | (-9,c) (-7,b) (-5,a) (old (-5,c) erased) |
| TOP | **c b** |

**Complexity:** consume O(log n). getTopK O(K). Memory O(distinct keys).

**Edge cases / traps:**
- The count is the new absolute value, not an increment, so replace it instead of adding to it.
- Forgetting to erase the old pair leaves duplicate keys in the top-K.
- Fewer than K distinct keys → return all of them.
- Counts go up to 1e18, so use `long long`. `-count` is still safe.
- Ties are broken by `std::string` order, so `"B" < "a"`.

**If the interviewer asks:**
- *Why not a heap?* A heap can't update or delete an arbitrary entry. You'd need lazy deletion, and stale entries would pile up.
- *Increments instead of absolute counts?* Same structure: read the old count from `counts`, add to it, then erase and insert.
- *Top-K queried far more often than updates?* Cache the answer and invalidate it only when an update touches the current top K or beats the K-th count.
- *Huge key space?* Use an approximate count-min sketch plus a small heap of heavy hitters.

---

### C26 Correct Brackets
**Problem in one line:** Count the (position, bracket) pairs where inserting one `(` or `)` into `s` makes a valid bracket sequence.

**Key idea:** Use prefix balances (`+1` for `(`, `−1` for `)`). Valid = all balances ≥ 0 and final = 0. One insertion changes the final balance by ±1, so the original total must be −1 (insert `(`) or +1 (insert `)`). Inserting at p leaves the prefix alone and shifts every balance from p on by the inserted bracket, so check the prefix directly and the suffix with a suffix-minimum array.

**Step by step:**
1. `balance[i]` = balance after the first i characters (`balance[0] = 0`).
2. `total = balance[n]`; if it's not ±1, return 0. `shift = +1` if total is −1 (insert `(`), else −1 (insert `)`).
3. `minFrom[p] = min(balance[p..n])`, built right to left.
4. For p = 0..n: if `balance[p] < 0`, stop (the untouched prefix is already broken, and it stays broken for larger p). Otherwise position p works iff `minFrom[p] + shift ≥ 0`.

**Worked example:** `"(()"` → balance = `[0, 1, 2, 1]`, total = +1, so insert `)` (shift −1). minFrom = `[0, 1, 1, 1]`.

| p | prefix ok? | minFrom[p] − 1 | counts? | result |
|---|---|---|---|---|
| 0 | yes | −1 | no | `)(()` |
| 1 | yes | 0 | yes | `()()` |
| 2 | yes | 0 | yes | `(())` |
| 3 | yes | 0 | yes | `(())` |

Answer **3**. Positions 2 and 3 give the same string but count separately. The prompt example `"(())"` has total 0, so the answer is 0.

**Complexity:** O(n) time, O(n) space.

**Edge cases / traps:**
- Empty string → 0 (total is 0).
- Count positions, not distinct strings.
- n up to 1e6: no O(n²) "try every insertion and re-validate".
- The prefix check is `balance[j] ≥ 0` for j ≤ p (before the shift), and the suffix check includes `balance[p]` itself.

**If the interviewer asks:**
- *Could it be O(1) space?* Yes: compute the suffix minimum on the fly by scanning right to left and counting from the end, with a separate prefix-validity pass.
- *What about deleting one bracket instead?* Same idea, mirrored: the total must be ±1 and the shift is applied after the deleted position.
- *Several bracket types?* Balances no longer work; you'd need a stack, and counting insertions gets much harder.

---

### C27 Nearest Rook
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

---

### C28 Vacuum Cleaner
**Problem in one line:** Using only move up/down/left/right (returns false at a wall) and `clean()`, clean every cell reachable from an unknown start in an unknown room.

**Key idea:** Backtracking DFS in invented coordinates: start is (0,0). Clean, try each direction, recurse on success, then move back the opposite way. Remember visited cells and walls.

**Step by step:**
1. `explore(row, col)`: mark known, `clean()`.
2. For d in up, right, down, left: skip the neighbour if it's known.
3. If `move(d)` succeeds: `explore(neighbour)`, then `move((d + 2) % 4)` to come back.
4. If it fails: mark the neighbour known (a wall) so you never bump it again.

**Worked example:** room `X..` / `.X.` with the start at row 0, col 1 → (0,0) in our coordinates.
- Clean (0,0). Up: wall. Right: move to (0,1), clean; its up and right are walls; down: move to (1,1), clean, dead end, move up; left = (0,0) is known; move left back.
- Down from (0,0): wall. Left: wall.
- The cell at row 1, col 0 is not reachable (walled off), so it's correctly left alone. Result: OK.

**Complexity:** O(R·C) robot calls and time (times log for the set), O(R·C) space.

**Edge cases / traps:**
- Forgetting to move back after the recursive call: the robot is then somewhere other than where your coordinates say.
- Not recording walls: you bump them again (more calls, but not more moves).
- Budget: successful moves ≤ 4 × reachable cells. DFS uses 2 per tree edge, which is fine.
- Leaving the room behaves like hitting a wall.

**If the interviewer asks:**
- *Why invent coordinates?* The robot never tells you where it is; only relative positions matter.
- *What if the robot had a facing direction with turnLeft/turnRight?* Track the heading and rotate before each move; going back = turn 180°, move, turn 180°.
- *Recursion depth?* Up to the number of cells (14,400 here), which is fine; for huge rooms use an explicit stack of (cell, next direction).

---

### C29 Linear Interpolator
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

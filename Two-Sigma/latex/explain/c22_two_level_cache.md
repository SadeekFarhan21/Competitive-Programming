## C22 Two-Level Cache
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

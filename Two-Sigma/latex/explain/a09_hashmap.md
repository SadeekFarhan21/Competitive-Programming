## A09 HashMap from Scratch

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

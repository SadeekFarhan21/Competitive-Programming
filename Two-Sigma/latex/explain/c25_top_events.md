## C25 Top Events (top-K stream)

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

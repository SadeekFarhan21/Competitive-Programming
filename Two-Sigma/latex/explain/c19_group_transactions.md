## C19 Group Transactions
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

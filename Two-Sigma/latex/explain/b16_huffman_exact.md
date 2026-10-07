## B16 Huffman Encode / Decode (exact tie-breaking)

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

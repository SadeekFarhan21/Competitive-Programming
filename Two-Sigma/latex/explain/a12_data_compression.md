## A12 Data Compression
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

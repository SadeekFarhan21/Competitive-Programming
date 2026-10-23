# B16. Huffman Coding with Exact Tie-Breaking

## Statement

A market-data feed compresses its messages with a Huffman code before sending them. The sender and the receiver must build exactly the same code, so every tie in the construction is broken by a fixed rule. Your job is to implement both ends.

Implement a class with two methods:

- `string encode(const string& s)` builds a code from $s$ as described below and returns the encoding of $s$: the concatenation of the codes of its characters, in order.
- `string decode(const string& bits)` receives the output of the most recent call to `encode` and must return the original string, using the code that call built.

The code is built from $s$ with exactly these rules:

- **Rule 1.** Count the frequency of every distinct character of $s$. Each distinct character becomes a leaf node with that frequency.
- **Rule 2.** Every node has a **key**. A leaf's key is its character. An internal node's key is the smallest character anywhere in its subtree. Characters are compared by their ASCII codes.
- **Rule 3.** While more than one node remains, remove the smallest node $x$ and then the smallest remaining node $y$, where nodes are compared by (frequency, key): lower frequency first, and on equal frequency, smaller key first. Create a new node with frequency equal to the sum of their frequencies, whose **left** child is $x$ (edge labelled `0`) and whose **right** child is $y$ (edge labelled `1`). Put the new node back.
- **Rule 4.** The code of a character is the sequence of edge labels on the path from the root to its leaf.
- **Rule 5.** If $s$ has exactly one distinct character, its code is `0`. The encoding of the empty string is the empty string.

The class looks like this:

```
class Huffman {
public:
    string encode(const string& s);
    string decode(const string& bits);
};
```

## Input

The first line contains a single integer $T$, the number of strings.

Each of the next $T$ lines contains one string $s$.

## Output

For each string, print two lines. The first line is `encode(s)`. The second line is `MATCH` if `decode(encode(s))` equals $s$, and `MISMATCH` otherwise.

## Constraints

- $1 \le T$
- $1 \le |s| \le 10^5$, and the sum of $|s|$ over all strings does not exceed $2 \cdot 10^5$
- $s$ consists of printable ASCII characters with codes from $33$ to $126$ (no spaces)

## Examples

```input
4
aabbbc
zzzz
ba
abcd
```

## Note

In the first string the frequencies are `a`: 2, `b`: 3, `c`: 1. The two smallest nodes are $(1, \texttt{c})$ and then $(2, \texttt{a})$; they are joined into a node of frequency $3$ with key `a`, left child `c` and right child `a`. Now two nodes of frequency $3$ remain: the new node with key `a` and the leaf `b`. The key `a` is smaller, so the new node becomes the left child of the root and `b` the right child. The codes are `c` = `00`, `a` = `01`, `b` = `1`, and `aabbbc` encodes to `01` `01` `1` `1` `1` `00`.

In the second string there is only one distinct character, so its code is `0` and `zzzz` encodes to `0000`.

In the third string `a` and `b` both have frequency $1$. The key `a` is smaller, so `a` is the left child and gets code `0`, and `b` gets code `1`. The string `ba` encodes to `10`.

In the fourth string all four characters have frequency $1$. First `a` and `b` are joined (key `a`), then `c` and `d` (key `c`). The two new nodes both have frequency $2$; the one with key `a` becomes the left child of the root. The codes are `a` = `00`, `b` = `01`, `c` = `10`, `d` = `11`.

In every case decoding the bits gives back the original string, so each second line is `MATCH`.

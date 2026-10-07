# A12. Data Compression

## Statement

A trading firm archives terabytes of order-book messages every day. Storage is expensive, so the infrastructure team wants each message written with as few bits as possible, using a code that can be decoded unambiguously.

Implement a codec with two methods.

```
class Codec {
public:
    string encode(const string& a);
    string decode(const string& bits);
};
```

- `encode(s)` returns a string of `'0'` and `'1'` characters. It must assign every byte value that occurs in $s$ a fixed, non-empty bit string (its *codeword*), such that no codeword is a prefix of another codeword, and output the concatenation of the codewords of the characters of $s$.
- Among all such assignments for this particular $s$, the encoded length must be the **minimum possible**.
- If $s$ has exactly one distinct character, its codeword has length exactly $1$, so the output has length $|s|$.
- `decode(bits)` returns the original string: `decode(encode(s)) == s` for any bytes, including `'\0'` and bytes $\ge 128$.
- `encode("")` returns `""`, and `decode("")` returns `""`.
- Calls alternate: `encode(A)`, `decode(A')`, `encode(B)`, `decode(B')`, $\ldots$, where $A'$ is the output of `encode(A)`. `decode` only ever receives the output of the most recent `encode`, so the codec object may keep state between the two calls.

## Input

The first line contains an integer $Q$, the number of commands. Then $Q$ commands follow.

- `ENCODE s`: $s$ is a single token of printable, non-space characters. The program calls `encode(s)`.
- `ENCODEB n`, followed by a line of $n$ integers between $0$ and $255$: the program builds the string whose bytes are these values and calls `encode` on it. $n$ may be $0$, in which case the following line is empty.
- `DECODE`: the program calls `decode` on the output of the most recent encode.

## Output

- For each `ENCODE` and `ENCODEB`, print the length of the encoded string, then a space, then `OK` if it contains only `'0'` and `'1'`, or `BAD` otherwise.
- For each `DECODE`, print `MATCH` if it returned the original string, otherwise `MISMATCH`.

The bit string itself is never printed, so any valid code of minimum length is accepted.

## Constraints

- $1 \le Q$
- $0 \le |s| \le 10^6$ for every encoded string

## Examples

```input
8
ENCODE abracadabra
DECODE
ENCODE zzz
DECODE
ENCODEB 0

DECODE
ENCODEB 5
0 200 0 255 0
DECODE
```

## Note

In `abracadabra` the letter `a` occurs $5$ times, `b` and `r` twice each, and `c` and `d` once each. One optimal prefix-free code is `a` $\to$ `0`, `b` $\to$ `10`, `r` $\to$ `110`, `c` $\to$ `1110`, `d` $\to$ `1111`, with total length $5 \cdot 1 + 2 \cdot 2 + 2 \cdot 3 + 1 \cdot 4 + 1 \cdot 4 = 23$. No prefix-free code does better. Other codes of length $23$ are equally valid.

The string `zzz` has one distinct character, which costs exactly $1$ bit, so the length is $3$.

`ENCODEB 0` encodes the empty string, giving the empty output of length $0$.

The last string has bytes $0, 200, 0, 255, 0$: byte $0$ three times and bytes $200$ and $255$ once each. Codewords `0`, `10`, `11` give $3 \cdot 1 + 2 + 2 = 7$ bits.

Every `DECODE` must recover its original string exactly, so each prints `MATCH`.

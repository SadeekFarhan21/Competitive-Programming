# C26. Correct Brackets

## Statement

A config parser at a trading firm rejects any expression whose parentheses are unbalanced. An engineer notices that many rejected expressions are just one bracket away from being valid, and wants to know in how many ways a single typo could be fixed.

A **valid bracket sequence** is a string of `(` and `)` in which every prefix has at least as many `(` as `)`, and the whole string has equally many of each. For example, `(())()` is valid, while `)(` and `(()` are not. The empty string is valid.

You are given a string $s$ of length $n$ made of `(` and `)`. Count the pairs $(p, c)$ such that inserting the character $c$ at position $p$ of $s$ gives a valid bracket sequence. Here $p$ is one of $0, 1, \ldots, n$ (insert before the character with index $p$, or at the end when $p = n$), and $c$ is `(` or `)`.

Pairs that produce the same resulting string are still counted separately. If $s$ is empty, the answer is $0$.

Implement `int countInsertions(const string& s)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case is one line containing the integer $n$, followed by the string $s$ of length $n$. When $n = 0$ the string is omitted.

## Output

For each test case, print a single integer: the number of valid insertions.

## Constraints

- $1 \le T$
- $0 \le n \le 10^6$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^6$
- $s$ contains only the characters `(` and `)`.

## Examples

```input
5
3 (()
1 )
2 ()
3 )((
0
```

## Note

In the first test case, inserting `)` at position $1$ gives `()()`, and inserting `)` at position $2$ or $3$ gives `(())`. All three are valid, so the answer is $3$; the last two count separately even though they give the same string. Inserting `)` at position $0$ gives `)(()`, which is not valid, and inserting any `(` leaves more `(` than `)`.

In the second test case, only inserting `(` at position $0$ works, giving `()`.

In the third test case, the result always has odd length, so it can never be valid.

In the fourth test case, we would need to insert a `)` to balance the counts, but every such result starts with `)`, so the answer is $0$.

In the fifth test case $s$ is empty, so the answer is $0$.

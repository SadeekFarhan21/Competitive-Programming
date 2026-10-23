# A02. Exchange Rate

## Statement

A treasury desk needs to move money from one currency to another. A direct quote is not always the best deal: converting through one or more intermediate currencies can give a better overall rate. The desk wants the best rate it can get without converting through the same currency twice.

You are given $n$ currencies with distinct names and an $n \times n$ table of rates. If $r_{i,j} > 0$, one unit of currency $i$ can be converted into $r_{i,j}$ units of currency $j$. If $r_{i,j} \le 0$, there is no direct conversion from $i$ to $j$. The table is not necessarily symmetric: $r_{i,j}$ and $r_{j,i}$ are unrelated.

A **conversion path** from $s$ to $d$ is a sequence of currencies $c_0 = s, c_1, \ldots, c_k = d$ in which no currency appears twice and every step $c_{t-1} \to c_t$ is available. Its rate is the product of the rates of its $k$ steps: $r_{c_0,c_1} \cdot r_{c_1,c_2} \cdot \ldots$, ending with the rate from $c_{k-1}$ to $c_k$.

Find the maximum rate over all conversion paths from the source currency to the destination currency, with these special cases:

- If the source or the destination is not one of the $n$ names, the answer is $-1$.
- Otherwise, if the source and the destination are the same currency, the answer is $1$.
- Otherwise, if no conversion path exists, the answer is $-1$.

Implement `double bestRate(const vector<string> &names, const vector<vector<double>> &rate, const string &src, const string &dst)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $n$. The next line contains $n$ distinct currency names. Each of the next $n$ lines contains $n$ real numbers: the $j$-th number on the $i$-th of these lines is $r_{i,j}$. The last line of the test case contains two names: the source and the destination. These names may be names that do not appear in the table.

## Output

For each test case, print the answer on its own line with exactly $6$ digits after the decimal point.

## Constraints

- $1 \le T$
- $1 \le n \le 10$
- $0 \le r_{i,j} \le 10$
- Names consist of letters and digits.

## Examples

```input
5
4
USD CAD EUR CNY
1 1.3 1 6.49
0.72 1 0.9 5.5
1.1 1.1 1 7.3
0.18 0.2 0.136 1
USD CNY
3
A B C
1 2 0
0 1 0
5 0 1
C B
3
A B C
1 2 0
0 1 0
5 0 1
B A
1
X
1
X X
1
X
1
X JPY
```

## Note

In the first test case the direct rate from `USD` to `CNY` is $6.49$. Going through `EUR` gives $1 \cdot 7.3 = 7.3$, and going through `CAD` gives $1.3 \cdot 5.5 = 7.15$. The best path uses two intermediate currencies: `USD` $\to$ `CAD` $\to$ `EUR` $\to$ `CNY` gives $1.3 \cdot 0.9 \cdot 7.3 = 8.541$. Every other path without a repeated currency gives less.

In the second test case there is no direct conversion from `C` to `B`, but `C` $\to$ `A` $\to$ `B` gives $5 \cdot 2 = 10$.

In the third test case `B` has no available conversion to any other currency, so `A` cannot be reached and the answer is $-1$.

In the fourth test case the source and the destination are the same, so the answer is $1$. In the fifth test case `JPY` is not in the table, so the answer is $-1$.

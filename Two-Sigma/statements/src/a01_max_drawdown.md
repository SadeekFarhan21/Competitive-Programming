# A01. Maximum Drawdown

## Statement

A portfolio manager is reviewing the daily closing prices of a stock. The worst thing that can happen to an investor is to buy at a high point and watch the price fall before selling. Risk teams measure this with the **maximum drawdown**: the largest drop from a price to any price that comes *later* in the series.

You are given the prices $p_1, p_2, \ldots, p_n$ in chronological order. Find the maximum value of $p_i - p_j$ over all pairs of days with $i < j$. If the price never falls, the maximum drawdown is $0$.

Implement `long long maxDrawdown(const vector<int>& prices)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case consists of two lines. The first line contains an integer $n$, the number of days. The second line contains $n$ integers $p_1, p_2, \ldots, p_n$, the prices in order. When $n = 0$ the second line is empty.

## Output

For each test case, print a single integer: the maximum drawdown.

## Constraints

- $1 \le T$
- $0 \le n \le 3 \cdot 10^5$, and the sum of $n$ over all test cases does not exceed $3 \cdot 10^5$
- $1 \le p_i \le 10^9$

## Examples

```input
4
6
1 9 6 7 5 8
5
1 2 3 4 5
1
42
0

```

## Note

In the first test case the largest drop is from $9$ (day 2) to $5$ (day 5), so the answer is $9 - 5 = 4$. The drop from $9$ to $1$ does not count because the $1$ comes *before* the $9$.

In the second test case the price only rises, so the answer is $0$. The same holds for a single day and for an empty series.

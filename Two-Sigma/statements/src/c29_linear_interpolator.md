# C29. Linear Interpolator

## Statement

A rates desk knows the yield of a bond curve only at a few maturities. To price an instrument with any other maturity, they connect the known points with straight lines and read the value off that piecewise linear curve.

You are given $n$ known points $(x_1, y_1), (x_2, y_2), \ldots, (x_n, y_n)$ with $x_1 < x_2 < \ldots < x_n$, and $q$ query coordinates. For a query $x$ with $x_i \le x \le x_{i+1}$, the answer is

$y = y_i + (x - x_i) \cdot (y_{i+1} - y_i) / (x_{i+1} - x_i)$.

A query equal to a known $x_i$ returns exactly $y_i$. Every query lies in $[x_1, x_n]$. The queries are not sorted.

Implement `vector<double> interpolate(const vector<int>& xs, const vector<int>& ys, const vector<int>& queries)`. It returns one value per query, in the same order.

## Input

The first line contains an integer $n$. Each of the next $n$ lines contains two integers $x_i$ and $y_i$. The next line contains an integer $q$, and the line after it contains $q$ integers: the queries.

## Output

Print one line with the $q$ answers in query order, separated by single spaces. Each answer is printed with exactly $6$ digits after the decimal point. A value that would print as `-0.000000` is printed as `0.000000`.

## Constraints

- $2 \le n \le 2 \cdot 10^5$
- $1 \le q \le 2 \cdot 10^5$
- $x_1 < x_2 < \ldots < x_n$
- $-2^{31} \le x_i, y_i \le 2^{31} - 1$
- $x_1 \le$ every query $\le x_n$

## Examples

```input
4
-3 2
0 0
3 1
5 -3
6
1 -3 -1 4 5 0
```

## Note

- $x = 1$ lies between $(0, 0)$ and $(3, 1)$: $y = 0 + 1 \cdot 1 / 3 = 0.333333\ldots$
- $x = -3$ is a known point, so $y = 2$.
- $x = -1$ lies between $(-3, 2)$ and $(0, 0)$: $y = 2 + 2 \cdot (-2) / 3 = 0.666666\ldots$, which rounds to $0.666667$.
- $x = 4$ lies between $(3, 1)$ and $(5, -3)$: $y = 1 + 1 \cdot (-4) / 2 = -1$.
- $x = 5$ and $x = 0$ are known points, giving $-3$ and $0$.

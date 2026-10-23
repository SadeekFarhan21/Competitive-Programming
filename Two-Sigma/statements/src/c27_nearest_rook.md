# C27. Nearest Rook

## Statement

A logistics team stores the positions of its warehouses as points on a grid of streets. A delivery truck can only drive straight along a street, so from a warehouse it can reach directly only the warehouses on the same vertical or the same horizontal line. For each queried warehouse, the team wants the closest one it can reach this way.

You are given $n$ points. Point $i$ has a unique name $\text{name}_i$ and integer coordinates $(x_i, y_i)$. For a queried point $P$, consider every *other* point $Q$ with $x_Q = x_P$ or $y_Q = y_P$. Among them, find the one with the smallest Manhattan distance $|x_P - x_Q| + |y_P - y_Q|$. If several are equally close, choose the lexicographically smallest name. If there is no such point, the answer is `NONE`.

The queried point itself never counts. Another point at the same coordinates as $P$ shares both lines and is at distance $0$, so it does count.

Implement:

```
vector<string> nearestRook(const vector<int>& x, const vector<int>& y,
                           const vector<string>& names, const vector<string>& queries);
```

It returns one answer per query, in order.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing $n$. Each of the next $n$ lines contains `name x y`. The next line contains $q$, and the line after it contains $q$ names separated by spaces: the queries. Every query is the name of one of the $n$ points. The same name may be queried more than once.

## Output

For each test case, print $q$ lines. The $j$-th line is the answer to the $j$-th query: a name, or `NONE`.

## Constraints

- $1 \le T$
- $1 \le n \le 10^5$ and $1 \le q \le 2 \cdot 10^4$; the sums of $n$ and of $q$ over all test cases do not exceed $10^5$
- $|x_i|, |y_i| \le 10^9$
- Names are distinct and consist of lowercase letters and digits.

## Examples

```input
2
5
a 1 1
b 1 4
c 5 1
d 3 4
e 1 -2
5
a b c d e
3
p 0 0
q 0 0
r 7 8
3
r p p
```

## Note

In the first test case:

- For `a` at $(1, 1)$: on the line $x = 1$ are `b` and `e`, both at distance $3$; on the line $y = 1$ is `c` at distance $4$. The tie between `b` and `e` goes to `b`.
- For `b` at $(1, 4)$: `a` is at distance $3$, `e` at $6$, and `d` (on $y = 4$) at $2$. The answer is `d`.
- For `c` at $(5, 1)$: no point has $x = 5$; on $y = 1$ is only `a`, so the answer is `a`.
- For `d` at $(3, 4)$: only `b` shares a line with it.
- For `e` at $(1, -2)$: `a` at distance $3$ is closer than `b` at $6$.

In the second test case, `r` shares no line with any other point, so the answer is `NONE`. Points `p` and `q` have the same coordinates, so `q` is at distance $0$ from `p`. The query `p` appears twice and is answered twice.

# B14. Maximum Independent Set on a Tree

## Statement

A compliance team is forming a review panel for a sensitive audit. To avoid conflicts of interest, no two panel members may know each other. The team has a list of which employees know each other, and this acquaintance network happens to contain no cycles.

There are $n$ people, numbered $0, 1, \ldots, n - 1$, and $n - 1$ pairs $(u, v)$ of people who know each other. These pairs form a tree: the graph is connected, and it has no cycles, no repeated pairs and no pair of a person with themselves. A set of people is **independent** if no two people in it know each other. Find the size of the largest independent set.

When $n = 1$ there are no pairs, and the answer is $1$.

Implement `int maxIndependentSet(int n, const vector<pair<int, int>>& edges)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $n$, the number of people. Each of the next $n - 1$ lines contains two integers $u$ and $v$: people $u$ and $v$ know each other.

## Output

For each test case, print a single integer: the size of the largest independent set.

## Constraints

- $1 \le T$
- $1 \le n \le 10^5$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^5$
- $0 \le u, v \le n - 1$, $u \ne v$
- The pairs of each test case form a tree on all $n$ people.

## Examples

```input
3
5
0 1
0 2
1 3
1 4
1
4
0 1
1 2
2 3
```

## Note

In the first test case person $0$ knows $1$ and $2$, and person $1$ also knows $3$ and $4$. The set $\{2, 3, 4\}$ is independent and has size $3$. No set of size $4$ works: a set of four people leaves out only one person, and every such set still contains a pair who know each other ($0$ and $2$ if person $1$ is left out, $0$ and $1$ or $1$ and $3$ otherwise).

In the second test case there is one person and no pairs, so the answer is $1$.

In the third test case the people form the path $0 - 1 - 2 - 3$. The sets $\{0, 2\}$, $\{0, 3\}$ and $\{1, 3\}$ are independent, and no three of the four people are pairwise strangers, so the answer is $2$.

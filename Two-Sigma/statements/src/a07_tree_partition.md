# A07. Tree Partition

## Statement

A city's sewer network is a tree of pipes, and each junction carries a measured flow. The utility wants to install one valve that splits the network into two parts with flows as balanced as possible. The valve must sit on an existing pipe.

You are given a rooted tree with $n$ nodes numbered $0$ to $n - 1$. For each node $i$, $q_i$ is its parent, or $q_i = -1$ if $i$ is the root. There is exactly one root, and it can be any node. A parent may have a larger number than its child. Each node $i$ has an integer value $v_i$, which may be negative or zero.

Removing one edge $(i, q_i)$ splits the tree into two components. Let $S_1$ and $S_2$ be the sums of the values in the two components. Find the minimum possible value of $|S_1 - S_2|$ over all $n - 1$ edges.

Implement `long long minPartitionDiff(const vector<int>& parent, const vector<int>& values)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case consists of three lines. The first line contains an integer $n$. The second line contains $n$ integers $q_0, q_1, \ldots, q_{n-1}$. The third line contains $n$ integers $v_0, v_1, \ldots, v_{n-1}$.

## Output

For each test case, print a single integer: the minimum absolute difference.

## Constraints

- $1 \le T$
- $2 \le n \le 10^5$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^5$
- The parent array describes a valid tree with exactly one root.
- $-10^9 \le v_i \le 10^9$
- The tree can be a single path of $10^5$ nodes.

## Examples

```input
3
6
-1 0 0 1 1 2
1 2 2 1 1 1
4
2 2 -1 1
3 -1 4 5
2
1 -1
-5 0
```

## Note

In the first test case node $0$ is the root, nodes $1$ and $2$ are its children, nodes $3$ and $4$ are children of $1$, and node $5$ is a child of $2$. Cutting the edge between $0$ and $1$ gives the components $\{0, 2, 5\}$ and $\{1, 3, 4\}$, both with sum $4$, so the answer is $0$.

In the second test case node $2$ is the root, nodes $0$ and $1$ are its children, and node $3$ is a child of $1$. The total is $11$. Cutting above node $0$ gives $3$ and $8$ (difference $5$). Cutting above node $1$ gives $\{1, 3\}$ with sum $4$ and the rest with sum $7$ (difference $3$). Cutting above node $3$ gives $5$ and $6$ (difference $1$). The answer is $1$.

In the third test case there is only one edge. The components have sums $-5$ and $0$, so the answer is $5$.

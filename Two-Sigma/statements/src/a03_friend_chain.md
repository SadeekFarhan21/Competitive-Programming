# A03. Friend Chain

## Statement

A recruiting team mines a professional network to find the largest group of people who are connected through colleagues. Each record says that two people know each other through a specific company. Connections only chain together inside the same company: knowing someone at one firm says nothing about their contacts at another firm.

You are given $m$ records $(a_i, b_i, c_i)$: person $a_i$ and person $b_i$ are friends at company $c_i$. Every company forms its own separate friendship graph. Its vertices are all people who appear in at least one record of that company, and each record of that company is an edge. A person who appears in records of two companies is a separate vertex in each of the two graphs.

A **chain** is a connected component of one company's graph. Choose the chain with the most people. If several chains have the same largest size, choose the one with the largest product of ids. Print the product of the ids of the people in the chosen chain. If there are no records, print $0$.

A record $(a, a, c)$ adds person $a$ to company $c$'s graph without connecting them to anyone else. The same record may appear more than once.

Implement `long long friendChain(const vector<array<int, 3>>& edges)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $m$, the number of records. Each of the next $m$ lines contains three integers $a_i$, $b_i$ and $c_i$.

## Output

For each test case, print a single integer: the product of the ids in the chosen chain, or $0$ if $m = 0$.

## Constraints

- $1 \le T$
- $0 \le m \le 10^5$, and the sum of $m$ over all test cases does not exceed $10^5$
- $1 \le a_i, b_i \le 10^9$
- $0 \le c_i \le 10^9$
- The answer fits in a signed 64-bit integer.

## Examples

```input
4
5
1 2 7
2 3 7
3 4 7
5 6 8
6 1 8
4
1 2 0
3 4 1
2 3 1
2 3 1
3
4 4 1
2 7 2
3 5 3
0
```

## Note

In the first test case company $7$ has the chain $1 - 2 - 3 - 4$ with $4$ people, and company $8$ has the chain $5 - 6 - 1$ with $3$ people. Person $1$ belongs to both companies, but the two chains are not merged because they are in different companies. The largest chain has product $1 \cdot 2 \cdot 3 \cdot 4 = 24$.

In the second test case company $0$ has the chain $\{1, 2\}$ and company $1$ has the chain $\{2, 3, 4\}$ (the duplicate record changes nothing). The answer is $2 \cdot 3 \cdot 4 = 24$.

In the third test case the self-record puts person $4$ alone in a chain of size $1$ at company $1$. Companies $2$ and $3$ each have a chain of size $2$: $\{2, 7\}$ with product $14$ and $\{3, 5\}$ with product $15$. The sizes tie, so the larger product wins and the answer is $15$.

In the fourth test case there are no records, so the answer is $0$.

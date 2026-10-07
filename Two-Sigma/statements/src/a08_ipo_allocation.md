# A08. IPO Share Allocation

## Statement

A bank is running the book for an initial public offering. Investors have submitted bids, each naming a price per share, a number of shares and the time the bid arrived. The bank hands out shares according to a fixed priority scheme, and compliance wants to know which bidders end up with nothing.

There are $S$ shares on offer and $n$ bids. Bid $i$ is a tuple $(\text{id}_i, p_i, s_i, t_i)$: bidder $\text{id}_i$ asks for $s_i$ shares at price $p_i$, and the bid arrived at time $t_i$.

All ids are distinct. The shares are allocated as follows.

- Bids are grouped by price. Groups are processed one at a time, from the highest price to the lowest.
- If a group has a single bidder, they receive $\text{min}(s_i, R)$ shares, where $R$ is the number of shares still available.
- If a group has several bidders, order them by timestamp $t_i$ ascending; bidders with equal timestamps are ordered by id ascending. Shares are then handed out in passes. In each pass, every active bidder in this order receives one share. A bidder whose request $s_i$ is completely filled leaves the rotation. The group is finished when every bidder in it is filled.
- Allocation stops as soon as the supply runs out, or when every group has been processed. Supply can run out in the middle of a pass: the bidders later in that pass receive nothing more.

Return the ids of all bidders who received no shares at all, in ascending order.

Implement the function below, where `bids[i] = {id, price, shares, timestamp}` and `totalShares` is $S$.

```
vector<int> unallocatedBidders(const vector<array<int, 4>>& bids, int totalShares);
```

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing two integers $n$ and $S$: the number of bids and the number of shares on offer. Each of the next $n$ lines contains four integers $\text{id}_i$, $p_i$, $s_i$, $t_i$.

## Output

For each test case, print one line: the number $k$ of bidders who received no shares, followed by their $k$ ids in ascending order, separated by spaces. If $k = 0$, print just `0`.

## Constraints

- $1 \le T$
- $0 \le n \le 10^5$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^5$
- $0 \le S \le 10^6$, and the sum of $S$ over all test cases does not exceed $2 \cdot 10^6$
- $0 \le \text{id}_i, p_i, t_i \le 10^9$, and all $\text{id}_i$ in a test case are distinct
- $1 \le s_i \le 10^9$

## Examples

```input
4
4 3
1 5 5 0
2 7 8 1
3 7 1 5
4 10 2 2
4 2
7 5 3 2
3 5 1 2
5 5 4 1
9 2 1 0
4 100
7 5 3 2
3 5 1 2
5 5 4 1
9 2 1 0
0 5
```

## Note

The first test case has $S = 3$. Bidder $4$ is alone in the price $10$ group and receives $\text{min}(2, 3) = 2$ shares, so $1$ share is left.

The price $7$ group has bidders $2$ ($t = 1$) and $3$ ($t = 5$), so bidder $2$ goes first in each pass. In the first pass bidder $2$ receives the last share, and bidder $3$ gets nothing. Allocation stops, so bidder $1$ at price $5$ is never reached. Bidders $1$ and $3$ received nothing.

In the second test case $S = 2$. The price $5$ group has bidders $7$, $3$ and $5$. Bidder $5$ has the earliest timestamp. Bidders $3$ and $7$ share timestamp $2$, so bidder $3$ comes before bidder $7$ by id. The order is $5, 3, 7$. In the first pass bidders $5$ and $3$ each receive one share, and the supply runs out before bidder $7$'s turn. Bidder $9$ at price $2$ is never reached. The answer is bidders $7$ and $9$.

In the third test case the same bids meet a supply of $100$. The price $5$ group is filled completely ($4 + 1 + 3 = 8$ shares; bidder $3$ leaves the rotation after the first pass), and bidder $9$ then receives its single share. Nobody is left out, so the output is `0`.

The fourth test case has no bids, so the output is `0`.

# A05. Orderbook

## Statement

An exchange keeps a **backlog** of resting orders that have not been filled yet. Each new order is first matched against the best opposite orders in the backlog, and whatever cannot be filled is added to the backlog. At the end of the day, the exchange reports how many units are still resting.

You are given $n$ orders $(p_i, a_i, t_i)$, processed in the given order. Order $i$ wants to trade $a_i$ units at price $p_i$; it is a buy order if $t_i = 0$ and a sell order if $t_i = 1$. The backlog starts empty. When an order arrives:

- A **buy** order looks at the sell order with the lowest price in the backlog. If that price is $\le p_i$, the two orders are matched. Otherwise matching stops.
- A **sell** order looks at the buy order with the highest price in the backlog. If that price is $\ge p_i$, the two orders are matched. Otherwise matching stops.
- When two orders with remaining amounts $x$ and $y$ are matched, the smaller of $x$ and $y$ is removed from both. A backlog order whose amount drops to $0$ leaves the backlog. Matching repeats while the incoming order has units left and a matching backlog order exists.
- If the incoming order still has units left when matching stops, it joins the backlog with its remaining amount and its own price.

After all orders are processed, print the total amount of all orders in the backlog, modulo $10^9 + 7$.

Implement `int getNumberOfBacklogOrders(const vector<vector<int>>& orders)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $n$, the number of orders. Each of the next $n$ lines contains three integers $p_i$, $a_i$ and $t_i$.

## Output

For each test case, print a single integer: the total amount left in the backlog, modulo $10^9 + 7$.

## Constraints

- $1 \le T$
- $0 \le n \le 10^5$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^5$
- $1 \le p_i, a_i \le 10^9$
- $t_i$ is $0$ or $1$

## Examples

```input
4
4
10 5 0
15 2 1
25 1 1
30 4 0
4
5 3 0
8 2 0
6 4 1
6 2 0
2
1 1000000000 0
1 1000000000 0
0
```

## Note

In the first test case:

- Buy $5$ at $10$: the backlog has no sells, so it rests. Backlog: buy $10 \times 5$.
- Sell $2$ at $15$: the best buy is $10 < 15$, so it rests. Then sell $1$ at $25$ also rests.
- Buy $4$ at $30$: it matches the sell at $15$ ($2$ units), then the sell at $25$ ($1$ unit). The last unit rests as buy $30 \times 1$.

The backlog holds $5 + 1 = 6$ units.

In the second test case the sell of $4$ at $6$ first matches the highest buy, $8 \times 2$. The next best buy has price $5 < 6$, so the remaining $2$ units rest as sell $6 \times 2$. The final buy of $2$ at $6$ fills that sell exactly (equal prices match). Only buy $5 \times 3$ remains, so the answer is $3$.

In the third test case nothing matches, and the total $2 \cdot 10^9$ is printed modulo $10^9 + 7$, which is $999999993$. In the fourth test case there are no orders, so the answer is $0$.

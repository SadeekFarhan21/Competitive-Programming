# C21. Stock Prediction Game

## Statement

In a trading game, a player is shown a stock's daily price history and named days. For each named day, the player must point to the nearest other day on which the stock was cheaper. You are writing the answer key.

You are given prices $p_1, p_2, \ldots, p_n$, where $p_i$ is the price on day $i$ (days are numbered from $1$). For a queried day $d$, find a day $j$ with $p_j < p_d$ (strictly smaller) that minimises the distance $|j - d|$. The day $j$ may be before or after $d$. If two days are equally near, choose the smaller day number. If there is no such day, or if $d$ is not a valid day (that is, $d < 1$ or $d > n$), the answer is $-1$.

Implement `int predictAnswer(const vector<int>& prices, int day)` for a single query, and `vector<int> predictAnswers(const vector<int>& prices, const vector<int>& queries)`, which returns the answers to all queries in order. The driver calls `predictAnswers`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case consists of four lines. The first line contains an integer $n$. The second line contains $n$ integers $p_1, p_2, \ldots, p_n$. The third line contains an integer $q$, the number of queries. The fourth line contains $q$ integers, the queried days.

## Output

For each test case, print one line with the $q$ answers separated by single spaces, in query order.

## Constraints

- $1 \le T$
- $1 \le n \le 2 \cdot 10^5$ and $1 \le q \le 10^5$
- The sum of $n$ and the sum of $q$ over all test cases each do not exceed $4 \cdot 10^5$
- $0 \le p_i \le 10^9$
- Each queried day is a 32-bit signed integer; it may be outside $[1, n]$.

## Examples

```input
3
10
5 6 8 4 9 10 8 3 6 4
6
1 3 5 8 0 11
3
1 5 1
1
2
4
4 4 4 3
2
1 4
```

## Note

In the first test case:

- Day $1$ has price $5$. The nearest cheaper day is day $4$ (price $4$), at distance $3$.
- Day $3$ has price $8$. Day $2$ (price $6$) and day $4$ (price $4$) are both at distance $1$ and both cheaper, so the smaller day number, $2$, is chosen.
- Day $5$ has price $9$. Day $4$ and day $6$ are both at distance $1$, but day $6$ has price $10$, which is not cheaper. The answer is $4$.
- Day $8$ has price $3$, the lowest price of all, so the answer is $-1$.
- Days $0$ and $11$ are not valid days, so both answers are $-1$.

In the second test case day $2$ has price $5$, and days $1$ and $3$ (both price $1$) are equally near. The smaller day number, $1$, is chosen.

In the third test case day $1$ has price $4$. Days $2$ and $3$ also have price $4$, which is not *strictly* smaller, so the answer is day $4$. Day $4$ has the lowest price, so its answer is $-1$.

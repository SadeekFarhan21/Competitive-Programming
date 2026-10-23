# B17. Maximum Drawdown over Every Window

## Statement

A risk dashboard shows the maximum drawdown of a stock, but a single number for the whole history hides when the bad periods happened. The team wants a rolling view: the maximum drawdown inside every window of $k$ consecutive days.

You are given the prices $p_1, p_2, \ldots, p_n$ in chronological order and a window length $k$. The **drawdown** of a window $p_l, p_{l+1}, \ldots, p_r$ is the maximum value of $p_a - p_b$ over all pairs $l \le a < b \le r$, or $0$ if the price never falls inside the window (in particular, a window of one day has drawdown $0$).

For every $i = 1, 2, \ldots, n - k + 1$, find the drawdown of the window $p_i, p_{i+1}, \ldots, p_{i+k-1}$.

Implement `vector<long long> windowDrawdown(const vector<int>& prices, int k)`. It returns the $n - k + 1$ answers in order of the window's first day.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case consists of two lines. The first line contains two integers $n$ and $k$. The second line contains $n$ integers $p_1, p_2, \ldots, p_n$.

## Output

For each test case, print one line with $n - k + 1$ integers separated by single spaces: the drawdowns of the windows, from the window starting on day $1$ to the window starting on day $n - k + 1$.

## Constraints

- $1 \le T$
- $1 \le k \le n \le 10^5$, and the sum of $n$ over all test cases does not exceed $2 \cdot 10^5$
- $1 \le p_i \le 10^9$

## Examples

```input
3
6 3
1 9 6 7 5 8
4 1
5 3 8 1
5 5
4 6 2 7 3
```

## Note

In the first test case the windows are $[1, 9, 6]$, $[9, 6, 7]$, $[6, 7, 5]$ and $[7, 5, 8]$. Their largest drops are $9 - 6 = 3$, $9 - 6 = 3$, $7 - 5 = 2$ and $7 - 5 = 2$. In the first window the drop from $9$ to $1$ does not count, because the $1$ comes *before* the $9$.

In the second test case $k = 1$, so every window has a single day and every drawdown is $0$.

In the third test case $k = n$, so there is one window: the whole series. Its largest drop is from $7$ (day 4) to $3$ (day 5), which is $4$. The drop from $6$ to $2$ is also $4$.

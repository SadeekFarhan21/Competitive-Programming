# C18. Circular Subarray

## Statement

A trading desk runs the same strategy every day of a recurring cycle, and the daily profits and losses repeat. The desk wants to know the best total profit it could have locked in by running the strategy for a stretch of consecutive days, where the stretch may wrap from the end of the cycle back to its start.

You are given a circular array $a_1, a_2, \ldots, a_n$: element $a_n$ is followed by $a_1$. A **circular subarray** is a non-empty run of consecutive elements along the circle, using each element at most once. That is, it is either $a_l, a_{l+1}, \ldots, a_r$ for some $l \le r$, or $a_l, \ldots, a_n, a_1, \ldots, a_r$ for some $r < l$. Find the maximum sum of a circular subarray.

The subarray must be non-empty, so if every element is negative the answer is negative.

Implement `long long maxCircularSubarray(const vector<int>& nums)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case consists of two lines. The first line contains an integer $n$. The second line contains $n$ integers $a_1, a_2, \ldots, a_n$.

## Output

For each test case, print a single integer: the maximum sum of a circular subarray.

## Constraints

- $1 \le T$
- $1 \le n \le 3 \cdot 10^5$, and the sum of $n$ over all test cases does not exceed $3 \cdot 10^5$
- $-2^{31} \le a_i \le 2^{31} - 1$ (the answer may not fit in a 32-bit integer)

## Examples

```input
4
3
5 -3 5
4
1 -2 3 -2
3
-3 -2 -3
5
8 -1 -100 3 4
```

## Note

In the first test case the best choice wraps around: $a_3, a_1 = 5, 5$ with sum $10$. Taking all three elements gives only $7$.

In the second test case the best choice is the single element $3$. No longer run, wrapping or not, does better.

In the third test case every element is negative. The best non-empty choice is the single element $-2$.

In the fourth test case the best choice is $a_4, a_5, a_1 = 3, 4, 8$, which wraps around and has sum $15$. It avoids the $-100$. Without wrapping, the best is $8$ or $3 + 4 = 7$.

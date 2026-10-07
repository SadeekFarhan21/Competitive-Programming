# A10. Friends Invitation

## Statement

You are organising a dinner for your trading desk. Some pairs of colleagues do not get along, and you refuse to seat any such pair at the same table. You want to invite as many people as possible.

You are given a list of $m$ conflicting pairs $(a_i, b_i)$. The people are exactly the distinct ids that appear in at least one pair. Find the largest number of people you can invite such that no two invited people form a conflicting pair. If the list is empty, there is nobody to invite and the answer is $0$.

The same pair may appear several times, in either order: $(a, b)$ and $(b, a)$ describe the same conflict.

Implement `int maxInvite(const vector<pair<int, int>>& conflicts)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $m$, the number of pairs. Each of the next $m$ lines contains two integers $a_i$ and $b_i$, two people who conflict.

## Output

For each test case, print a single integer: the maximum number of people you can invite.

## Constraints

- $1 \le T$
- $0 \le m \le 500$
- $a_i \ne b_i$, and both fit in a signed 32-bit integer (ids can be negative)
- At most $30$ distinct ids appear in a test case

## Examples

```input
4
3
1 2
2 3
3 4
0
4
10 20
20 10
-5 10
30 40
5
1 2
2 3
3 4
4 5
5 1
```

## Note

In the first test case the people are $1, 2, 3, 4$ with conflicts $1$–$2$, $2$–$3$, $3$–$4$. Inviting $\{1, 3\}$ works, and no set of three people avoids every conflict, so the answer is $2$.

In the second test case there are no pairs, hence no people, and the answer is $0$.

In the third test case the first two pairs are the same conflict $10$–$20$. The people are $10, 20, -5, 30, 40$. The set $\{20, -5, 30\}$ has no conflicting pair. Four people would have to include both of $30$ and $40$, or both of $10$ and $20$, or $10$ together with $-5$, so the answer is $3$.

In the fourth test case the conflicts $1$–$2$, $2$–$3$, $3$–$4$, $4$–$5$, $5$–$1$ form a cycle. Any three of the five people include two neighbours on the cycle. So the answer is $2$, for example $\{1, 3\}$.

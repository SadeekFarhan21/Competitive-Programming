# C19. Group Transactions

## Statement

A shop's point-of-sale system logs one entry per item sold. At the end of the day the manager wants a summary: how many times each item was sold, with the best sellers first.

You are given a list of $n$ item names. Group equal names together and produce one string `name count` per distinct name, where `count` is the number of times the name appears and the two parts are separated by a single space. Sort the strings by count in descending order. Break ties by name in ascending order.

Names are compared as plain byte strings (the ordering of `std::string`): comparison is case-sensitive and uses ASCII codes, so for example `B` comes before `a`, and `app` comes before `apple`. If the list is empty, the result is empty.

Implement `vector<string> groupTransactions(const vector<string>& transactions)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $n$, the number of transactions. It is followed by $n$ item names separated by whitespace. When $n = 0$ no names follow.

## Output

For each test case, first print a line with an integer $k$, the number of distinct names. Then print the $k$ result strings, one per line, in sorted order.

## Constraints

- $1 \le T$
- $0 \le n \le 3 \cdot 10^5$, and the sum of $n$ over all test cases does not exceed $3 \cdot 10^5$
- Each test case has at most $5 \cdot 10^4$ distinct names.
- Each name has $1$ to $20$ printable ASCII characters and contains no whitespace.

## Examples

```input
3
5
notebook notebook mouse keyboard mouse
0
5
b B a apple app
```

## Note

In the first test case `mouse` and `notebook` both appear twice and `keyboard` once. The two names with count $2$ come first, ordered by name: `mouse` before `notebook`. Then comes `keyboard 1`.

In the second test case there are no transactions, so $k = 0$ and nothing else is printed.

In the third test case every name appears once, so the order is decided by the names alone. Upper-case letters come before lower-case ones, so `B` is first. A name that is a prefix of another comes before it, so the order continues `a`, `app`, `apple`, and `b` is last.

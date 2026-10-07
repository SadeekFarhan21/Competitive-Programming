# A06. Code Compilation

## Statement

A build farm compiles a monorepo made of many codebases. Some codebases depend on others and cannot start compiling until all of their dependencies are finished. The farm has unlimited machines, so every codebase starts as soon as it is allowed to. The release team wants the build timeline as a list of time slices, showing which codebases are compiling during each slice.

You are given $n$ codebases. Codebase $x$ takes $d(x)$ time units to compile and has a set $D(x)$ of dependencies. The start time and finish time of $x$ are

- $s(x)$ is the largest finish time $f(y)$ over all dependencies $y \in D(x)$, or $s(x) = 0$ if $D(x)$ is empty;
- $f(x) = s(x) + d(x)$.

A codebase compiles without interruption from $s(x)$ to $f(x)$. Let $e_0 < e_1 < \ldots < e_k$ be all distinct values among the start and finish times of all codebases. The build consists of $k$ **slices**: slice $j$ ($1 \le j \le k$) covers the time from $e_{j-1}$ to $e_j$, and the codebases compiling during it are exactly those with $s(x) \le e_{j-1}$ and $f(x) \ge e_j$. Describe slice $j$ by the string `<duration>,<name1>,<name2>,...`, where the duration is $e_j - e_{j-1}$, followed by the names of the codebases compiling during the slice. A codebase can appear in several consecutive slices.

If the dependencies contain a cycle (including a codebase that depends on itself), no build is possible and `buildSchedule` must return an empty list. If there are no codebases, it also returns an empty list.

Implement `vector<string> buildSchedule(const map<string, int>& time, const map<string, set<string>>& deps)`.

The order of names inside a slice does not matter: the driver prints them sorted.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing an integer $n$, the number of codebases. Each of the next $n$ lines contains a name and an integer $d(x)$, the compile time of that codebase.

The next line contains an integer $m$. Each of the next $m$ lines has the form `name k dep_1 ... dep_k`: the codebase `name` depends on the $k$ codebases `dep_1`, ..., `dep_k`, where $k \ge 0$. A codebase that does not appear in these $m$ lines has no dependencies. Every name in these lines is one of the $n$ codebases.

## Output

For the $i$-th test case, print the line `Case #i:`. Then print the slices in time order, one per line, with the names inside each slice sorted in increasing lexicographic (ASCII) order. If the dependencies contain a cycle, print the single line `CYCLE` instead of the slices. If $n = 0$, print nothing after the `Case #i:` line.

## Constraints

- $1 \le T$
- $0 \le n \le 1000$, and the total number of dependencies in a test case is at most $5000$
- $1 \le d(x) \le 10^4$
- Names are distinct and consist of letters and digits.

## Examples

```input
3
5
A 1
B 3
C 2
D 2
E 4
4
B 1 A
C 1 A
D 2 B C
E 2 A C
2
a 1
b 1
2
a 1 b
b 1 a
0
0
```

## Note

In the first test case `A` runs from $0$ to $1$. `B` and `C` both start at $1$; `C` finishes at $3$ and `B` at $4$. `E` waits for `A` and `C`, so it runs from $3$ to $7$. `D` waits for `B` and `C`, so it runs from $4$ to $6$. The distinct event times are $0, 1, 3, 4, 6, 7$, which give five slices: `A` alone for $1$ unit, `B` and `C` for $2$, `B` and `E` for $1$, `D` and `E` for $2$, and `E` alone for $1$.

In the second test case `a` depends on `b` and `b` depends on `a`, which is a cycle, so the output is `CYCLE`.

In the third test case there are no codebases, so only the `Case #3:` line is printed.

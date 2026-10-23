# A04. Map Equivalence

## Statement

A satellite-imaging team compares two scans of the same coastline taken a month apart. Each scan is a grid in which every cell is land or water. The team wants to know how many islands are exactly unchanged: same cells, same position, and not merged with or split from any other land.

You are given two grids $A$ and $B$, each with $n$ rows and $m$ columns. Every cell holds $0$ (water) or $1$ (land). Two land cells are adjacent if they share a side (up, down, left or right; diagonal cells are not adjacent). A **region** of a grid is a maximal set of land cells that are connected through adjacent land cells.

A region of $A$ **matches** if exactly the same set of cells is also a region of $B$. If a region of $A$ is only part of a larger region of $B$, or if it contains a region of $B$ together with extra cells, it does not match. Count the regions of $A$ that match.

Implement `int countMatchingRegions(const vector<vector<int>>& a, const vector<vector<int>>& b)`.

## Input

The first line contains a single integer $T$, the number of test cases.

Each test case starts with a line containing two integers $n$ and $m$. The next $n$ lines describe grid $A$, and the $n$ lines after them describe grid $B$. Each of these lines is a string of $m$ characters, each `0` or `1`.

## Output

For each test case, print a single integer: the number of matching regions.

## Constraints

- $1 \le T$
- $1 \le n, m \le 700$, and the sum of $n \cdot m$ over all test cases does not exceed $5 \cdot 10^5$

## Examples

```input
3
4 5
11000
10011
00000
01101
11000
10111
00000
01001
2 2
10
01
10
01
2 3
000
000
111
111
```

## Note

In the first test case, write $(r, c)$ for the cell in row $r$ and column $c$, both counted from $1$. Grid $A$ has four regions:

- $\{(1,1), (1,2), (2,1)\}$ is also a region of $B$, so it matches.
- $\{(2,4), (2,5)\}$ does not match: in $B$ these cells are part of the larger region $\{(2,3), (2,4), (2,5)\}$.
- $\{(4,2), (4,3)\}$ does not match: in $B$ cell $(4,3)$ is water, so the region of $B$ is only $\{(4,2)\}$.
- $\{(4,5)\}$ is also a region of $B$, so it matches.

The answer is $2$.

In the second test case the two land cells touch only diagonally, so each grid has two separate single-cell regions, and both match. The answer is $2$.

In the third test case $A$ has no land at all, so there is nothing to match and the answer is $0$.

// A07. Sewer: Tree Partition (min difference)
//
// A tree with n nodes is given as a parent array: parent[i] is the parent of node i,
// and the root has parent -1. values[i] is the value on node i. Cut exactly one edge
// to split the tree into two components. Return the minimum possible absolute
// difference between the sums of the two components.
//
// Example: parent = [-1, 0, 0, 1, 1, 2], values = [1, 2, 2, 1, 1, 1] -> 0.
//   Cutting the edge 0-1 gives {0, 2, 5} and {1, 3, 4}, both with sum 4.
//
// Rules the tests assume:
//   - Exactly one root. It can be any index, and parents can have a larger index than
//     their children (the array is not in topological order).
//   - You must cut an existing edge (child, parent[child]), so n >= 2.
//   - Values can be negative or zero.
//   - The tree can be a path of 1e5 nodes. Deep recursion may overflow the stack, so
//     prefer an iterative DFS/BFS.
//
// Input:  T, then T test cases, each: n, a line of n parents, a line of n values.
// Output: one line per test case with the answer.
// Constraints: 2 <= n <= 1e5, sum of n <= 2e5, -1e9 <= values[i] <= 1e9.
#include <bits/stdc++.h>
using namespace std;

long long minPartitionDiff(const vector<int>& parent, const vector<int>& values) {
    // your code here
    return 0;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> parent(n), values(n);
        for (int& p : parent) {
            cin >> p;
        }
        for (int& v : values) {
            cin >> v;
        }
        cout << minPartitionDiff(parent, values) << "\n";
    }
}
#endif

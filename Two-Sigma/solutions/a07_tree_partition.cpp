// Reference solution for A07 (Sewer: Tree Partition). Spoilers.
//
// Key ideas:
//   1. Cutting the edge above node c splits the tree into c's subtree and everything
//      else. If sub[c] is the subtree sum, the two parts are sub[c] and total - sub[c],
//      so the difference is |total - 2 * sub[c]|. Try it for every non-root c.
//   2. Subtree sums need children before parents (postorder). Do it WITHOUT recursion
//      (a 1e5-node path would overflow the stack): BFS from the root lists every parent
//      before its children, so walking that list backwards adds each node into its parent.
//   3. The root is whichever node has parent -1 (not necessarily index 0).
//
// Complexity: O(n) time and space.
#include <bits/stdc++.h>
using namespace std;

long long minPartitionDiff(const vector<int>& parent, const vector<int>& values) {
    int n = parent.size();

    // parent array -> children lists, and find the root
    vector<vector<int>> children(n);
    int root = -1;
    for (int i = 0; i < n; i++) {
        if (parent[i] == -1) root = i;
        else children[parent[i]].push_back(i);
    }

    // BFS order: every node appears after its parent
    vector<int> order = {root};
    for (size_t k = 0; k < order.size(); k++) {
        for (int child : children[order[k]]) order.push_back(child);
    }

    // walk it backwards: each node is complete before it's added into its parent
    vector<long long> subtreeSum(values.begin(), values.end());
    for (int k = n - 1; k >= 1; k--) {  // k = 0 is the root, which has no parent
        int node = order[k];
        subtreeSum[parent[node]] += subtreeSum[node];
    }

    long long total = subtreeSum[root];
    long long best = LLONG_MAX;
    for (int node = 0; node < n; node++) {
        if (node == root) continue;  // you can only cut an edge, and the root has none above it
        best = min(best, llabs(total - 2 * subtreeSum[node]));
    }
    return best;
}

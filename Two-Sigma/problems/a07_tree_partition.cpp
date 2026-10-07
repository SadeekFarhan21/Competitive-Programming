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

struct TreeNode {
    long long val;
    vector<TreeNode*> children;  // any number of kids, not just left/right
    TreeNode(long long x) : val(x) {}
};

class Solution {
    long long total_sum = 0;
    long long best_diff = LLONG_MAX;

    long long compute_subtree_sum(TreeNode* root) {
        if (!root) {
            return 0;
        }
        long long current_sum = root->val;
        for (TreeNode* child : root->children) {
            current_sum += compute_subtree_sum(child);
        }
        // cut the edge above root: pieces are current_sum and total_sum - current_sum
        best_diff = min(best_diff, llabs(total_sum - 2 * current_sum));
        return current_sum;
    }

public:
    long long minDiff(TreeNode* root) {
        total_sum = compute_subtree_sum(root);    // pass 1: get the total
        best_diff = LLONG_MAX;                     // forget pass 1's scores
        for (TreeNode* child : root->children) {   // pass 2: score every real cut
            compute_subtree_sum(child);            // (root has no edge above it)
        }
        return best_diff;
    }
};

// parent array -> real nodes. nodes[i] is node i; returns the root
TreeNode* buildTree(const vector<int>& parent, const vector<int>& values, vector<TreeNode*>& nodes) {
    int n = parent.size();
    nodes.assign(n, nullptr);
    for (int i = 0; i < n; i++) {
        nodes[i] = new TreeNode(values[i]);
    }
    TreeNode* root = nullptr;
    for (int i = 0; i < n; i++) {
        if (parent[i] == -1) root = nodes[i];
        else nodes[parent[i]]->children.push_back(nodes[i]);
    }
    return root;
}

void freeTree(vector<TreeNode*>& nodes) {
    for (TreeNode* node : nodes) delete node;
}

long long minPartitionDiff(const vector<int>& parent, const vector<int>& values) {
    vector<TreeNode*> nodes;
    TreeNode* root = buildTree(parent, values, nodes);
    Solution solver;
    long long answer = solver.minDiff(root);
    freeTree(nodes);
    return answer;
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

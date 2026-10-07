// Reference solution for B14 (Maximum Independent Set on a Tree). Spoilers.
//
// Key ideas:
//   1. Root the tree anywhere (node 0). For each node u keep two numbers:
//        take[u] = best for u's subtree if u IS picked    = 1 + sum of skip[child]
//        skip[u] = best for u's subtree if u is NOT picked = sum of max(take[child], skip[child])
//      (if u is picked its children can't be; if not, each child does whatever is better)
//   2. Answer = max(take[root], skip[root]).
//   3. Children must be finished before parents. Avoid recursion (a 1e5 path would
//      overflow the stack): BFS from the root, then process that order backwards.
//   Follow-up: on a general graph MIS is NP-hard -> bitmask search for small n (A10);
//   for bipartite graphs, MIS = n - maximum matching (Konig).
//
// Complexity: O(n) time and space.
#include <bits/stdc++.h>
using namespace std;

int maxIndependentSet(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n);
    for (auto [u, v] : edges) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // BFS from 0: records each node's parent and an order with parents before children
    vector<int> order = {0}, parent(n, -1);
    vector<bool> visited(n, false);
    visited[0] = true;
    for (size_t k = 0; k < order.size(); k++) {
        int u = order[k];
        for (int v : adj[u]) {
            if (visited[v]) continue;
            visited[v] = true;
            parent[v] = u;
            order.push_back(v);
        }
    }

    vector<int> take(n, 1), skip(n, 0);  // take starts at 1: the node itself
    for (int k = n - 1; k >= 1; k--) {   // children first; k = 0 is the root
        int child = order[k], p = parent[child];
        take[p] += skip[child];
        skip[p] += max(take[child], skip[child]);
    }
    return max(take[0], skip[0]);
}

// LC4. Friend Chain
//
// Input is a list of [from, to, company]. Within one company, friendship is
// transitive. Find the longest chain of friends and return the product of the ids.
//
// Rules the tests assume:
//   - Each company is its own friendship graph; a person in two companies is
//     counted separately in each.
//   - A "chain" is a connected component inside one company.
//   - Pick the component with the most people; on a tie, the larger product wins.
//   - Return the product of the ids in it (1-2-3-4 -> 24). Empty input -> 0.
//   - A self-edge [a, a, c] puts a alone in a component. Duplicate edges are allowed.
//
// Input:  T, then T test cases, each: m, then m lines "from to company".
// Output: one line per test case with the product.
// Constraints: 0 <= m <= 1e5, sum of m <= 1e5, 1 <= ids <= 1e9, 0 <= company <= 1e9,
//              the answer fits in a signed 64-bit integer.
#include <bits/stdc++.h>
using namespace std;
#define int long long
long long friendChain(const vector<array<int, 3>> &edges) {
    map<int, unordered_set<int>> connected_components;
    for (size_t i = 0; i < edges.size(); i++) {
        int from = edges[i][0];
        int to = edges[i][1];
        int company = edges[i][2];
        adj[company][from].push_back(to);
        adj[company][to].push_back(from);
    }

    int largest = 1;
    int highest_product = 0;
    for (const auto &x : connected_components) {
        long long company = x.first;
        unordered_set<int> members = x.second;
        int product = 1;
        int size = members.size();
        for (int m : members) {
            product *= m;
        }
        if (size > largest) {
            largest = size;
            highest_product = product;
        }
        if (size == largest) {
            highest_product = max(highest_product, product);
        }
    }
    return highest_product;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int m;
        cin >> m;
        vector<array<int, 3>> edges(m);
        for (auto &e : edges) {
            cin >> e[0] >> e[1] >> e[2];
        }
        cout << friendChain(edges) << "\n";
    }
}
#endif

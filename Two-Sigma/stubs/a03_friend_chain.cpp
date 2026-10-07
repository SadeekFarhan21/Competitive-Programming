// A03. Friend Chain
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

long long friendChain(const vector<array<int, 3>>& edges) {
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
        int m;
        cin >> m;
        vector<array<int, 3>> edges(m);
        for (auto& e : edges) {
            cin >> e[0] >> e[1] >> e[2];
        }
        cout << friendChain(edges) << "\n";
    }
}
#endif

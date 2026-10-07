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

struct DSU {
    unordered_map<int, int> parent;
    int find(int x) {
        if (!parent.count(x)) {
            parent[x] = x;
        }

        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        parent[find(a)] = find(b);
        // parent[find(b)] = find(a)
    }
};

long long
friendChain(const vector<array<int, 3>> &edges) {
    // your code here
    unordered_map<int, DSU> companies;
    for (const auto &[from, to, company] : edges) {
        companies[company].unite(from, to);
    }

    bool found = false;
    int best_size = 0;
    long long best_product = 0;
    for (auto &[company, dsu] : companies) {
        vector<int> people;
        for (const auto &[person, parent] : dsu.parent) {
            people.push_back(person);
        }

        unordered_map<int, pair<long long, long long>> m;
        for (int person : people) {
            int root = dsu.find(person);
            auto it = m.find(root);
            if (it == m.end()) {
                m[root] = {1, person};
            } else {
                it->second.first += 1;
                it->second.second *= person;
            }
        }

        for (const auto &[root, info] : m) {
            auto [size, product] = info;
            if (!found || size > best_size || (size == best_size && product > best_product)) {
                best_size = size;
                best_product = product;
                found = true;
            }
        }
    }
    return best_product;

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
        for (auto &e : edges) {
            cin >> e[0] >> e[1] >> e[2];
        }
        cout << friendChain(edges) << "\n";
    }
}
#endif

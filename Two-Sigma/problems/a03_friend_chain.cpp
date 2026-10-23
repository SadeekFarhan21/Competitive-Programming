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
#include <unordered_map>
#include <utility>
using namespace std;
#define ll long long

pair<ll, ll> size_and_product(vector<ll> &v) {
    ll product = 1;
    ll size = 0;
    for (int i = 0; i < v.size(); i++) {
        product *= v[i];
        size += 1;
    }
    return make_pair(size, product);
}

struct DSU {
    unordered_map<int, int> parent;
    int find(int a) {
        if (!parent.count(a)) {
            parent[a] = a;
        }

        while (a != parent[a]) {
            parent[a] = parent[parent[a]];
            a = parent[a];
        }
        return a;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        parent[a] = b;
    }
};

long long friendChain(const vector<array<int, 3>> &edges) {
    // your code here
    unordered_map<int, DSU> dsu_companies;
    for (const auto &[from, to, company] : edges) {
        dsu_companies[company].unite(from, to);
    }

    bool found = false;
    ll best_size = 0, best_product = 0;
    for (auto &[company, dsu] : dsu_companies) {
        vector<ll> people;
        for (auto [person, parent] : dsu.parent) {
            people.push_back(person);
        }

        unordered_map<ll, pair<ll, ll>> size_and_product;
        for (ll person : people) {
            ll root = dsu.find(person);
            auto it = size_and_product.find(root);
            if (it == size_and_product.end()) {
                size_and_product[root] = {1, person};
            } else {
                it->second.first += 1;
                it->second.second *= person;
            }
        }

        for (const auto &[root, info] : size_and_product) {
            auto [size, product] = info;
            if (!found || size > best_size || (size == best_size && product > best_product)) {
                found = true;
                best_size = size;
                best_product = product;
            }
        }
    }
    return best_product;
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

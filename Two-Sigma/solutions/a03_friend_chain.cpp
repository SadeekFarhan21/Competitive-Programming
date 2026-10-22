// Reference solution for A03 (Friend Chain). Spoilers.
//
// Key ideas:
//   1. Friendship is transitive inside one company, so a "chain" = connected component.
//      Union-find (DSU) builds components; keep ONE DSU PER COMPANY.
//   2. Ids go up to 1e9, so the DSU stores parents in a hash map instead of an array.
//   3. For every component compute (size, product of ids). Answer = product of the largest
//      component; on a size tie, the larger product wins. Empty input -> 0.
//
// Complexity: O(m * alpha) for the unions plus O(people) to collect components.
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    unordered_map<int, int> parent;

    int find(int x) {
        if (!parent.count(x)) {
            parent[x] = x; // first time we see x: it is its own component
        }
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; // path halving keeps trees shallow
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        parent[find(a)] = find(b);
    }
};

long long friendChain(const vector<array<int, 3>> &edges) {
    // 1) one DSU per company
    unordered_map<int, DSU> dsuByCompany;
    for (const auto &[from, to, company] : edges) {
        dsuByCompany[company].unite(from, to); // a self-edge just registers the person
    }

    // 2) every component of every company competes; keep the best (size, product)
    bool found = false;
    long long bestSize = 0, bestProduct = 0;
    for (auto &[company, dsu] : dsuByCompany) {
        // copy the people first: find() writes to dsu.parent while we'd be iterating it
        vector<int> people;
        for (const auto &[person, parent] : dsu.parent) {
            people.push_back(person);
        }

        unordered_map<int, pair<long long, long long>> sizeAndProduct; // root -> (size, product)
        for (int person : people) {
            int root = dsu.find(person);
            auto it = sizeAndProduct.find(root);
            if (it == sizeAndProduct.end()) {
                sizeAndProduct[root] = {1, person};
            } else {
                it->second.first += 1;
                it->second.second *= person;
            }
        }

        for (const auto &[root, info] : sizeAndProduct) {
            auto [size, product] = info;
            bool better = !found || size > bestSize || (size == bestSize && product > bestProduct);
            if (better) {
                found = true;
                bestSize = size;
                bestProduct = product;
            }
        }
    }
    return bestProduct; // 0 when there were no edges
}

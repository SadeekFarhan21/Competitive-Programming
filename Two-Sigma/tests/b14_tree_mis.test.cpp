#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "b14_tree_mis.cpp"
#undef int  // in case the solution uses #define int long long

using E = vector<pair<int, int>>;

static int brute(int n, const E& edges) {
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for (auto [u, v] : edges)
            if ((mask >> u & 1) && (mask >> v & 1)) { ok = false; break; }
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    return best;
}

// random labelled tree; path = true gives a path in shuffled order
static E randTree(mt19937& rng, int n, bool path) {
    vector<int> lab(n);
    iota(lab.begin(), lab.end(), 0);
    shuffle(lab.begin(), lab.end(), rng);
    E e;
    for (int k = 1; k < n; k++) {
        int a = lab[k], b = lab[path ? k - 1 : rng() % k];
        if (rng() % 2) swap(a, b);
        e.push_back({a, b});
    }
    shuffle(e.begin(), e.end(), rng);
    return e;
}

int main() {
    CASE("prompt-style example");
    CHECK_EQ(maxIndependentSet(5, {{0, 1}, {0, 2}, {1, 3}, {1, 4}}), 3);

    CASE("single node");
    CHECK_EQ(maxIndependentSet(1, {}), 1);

    CASE("two nodes");
    CHECK_EQ(maxIndependentSet(2, {{1, 0}}), 1);

    CASE("chain");
    CHECK_EQ(maxIndependentSet(4, {{0, 1}, {1, 2}, {2, 3}}), 2);
    CHECK_EQ(maxIndependentSet(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}), 3);

    CASE("star: take every leaf");
    CHECK_EQ(maxIndependentSet(6, {{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}}), 5);
    CHECK_EQ(maxIndependentSet(4, {{3, 0}, {3, 1}, {3, 2}}), 3);

    CASE("balanced binary tree, 7 nodes");
    CHECK_EQ(maxIndependentSet(7, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}}), 5);

    CASE("greedy 'take the root' is wrong");
    // root 0 has two children, each with two leaves: skipping the root wins
    CHECK_EQ(maxIndependentSet(7, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}, {2, 6}}), 5);
    CHECK_EQ(maxIndependentSet(3, {{0, 1}, {1, 2}}), 2);

    CASE("random vs brute force");
    mt19937 rng(1818);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 16 + 1;
        E e = randTree(rng, n, it % 5 == 0);
        int exp = brute(n, e);
        if (maxIndependentSet(n, e) != exp) {
            CHECK_EQ(maxIndependentSet(n, e), exp);
            cout << "      n: " << n << "  edges: " << th::str(e) << "\n";
            break;
        }
        CHECK(true);
    }

    CASE("deep path, n = 100000");
    CHECK_EQ(maxIndependentSet(100000, randTree(rng, 100000, true)), 50000);

    TIMED("n = 200000 random tree", 500) {
        volatile int r = maxIndependentSet(200000, randTree(rng, 200000, false));
        (void)r;
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a07_tree_partition.cpp"
#undef int  // in case the solution uses #define int long long

// For every non-root node c, sum the nodes whose ancestor chain passes through c.
static long long brute(const vector<int>& par, const vector<int>& val) {
    int n = par.size();
    long long total = 0, best = LLONG_MAX;
    for (int v : val) total += v;
    for (int c = 0; c < n; c++) {
        if (par[c] == -1) continue;
        long long s = 0;
        for (int i = 0; i < n; i++)
            for (int u = i; u != -1; u = par[u])
                if (u == c) { s += val[i]; break; }
        best = min(best, llabs(total - 2 * s));
    }
    return best;
}

// Random tree on n nodes with shuffled labels, so the root and parent order vary.
static vector<int> randTree(mt19937& rng, int n, bool path) {
    vector<int> lab(n), par(n);
    iota(lab.begin(), lab.end(), 0);
    shuffle(lab.begin(), lab.end(), rng);
    par[lab[0]] = -1;
    for (int k = 1; k < n; k++) par[lab[k]] = lab[path ? k - 1 : rng() % k];
    return par;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(minPartitionDiff({-1, 0, 0, 1, 1, 2}, {1, 2, 2, 1, 1, 1}), 0LL);

    CASE("two nodes");
    CHECK_EQ(minPartitionDiff({-1, 0}, {3, 8}), 5LL);
    CHECK_EQ(minPartitionDiff({1, -1}, {4, 4}), 0LL);

    CASE("single child chain");
    CHECK_EQ(minPartitionDiff({-1, 0, 1, 2}, {1, 1, 1, 1}), 0LL);
    CHECK_EQ(minPartitionDiff({-1, 0, 1, 2}, {10, 1, 1, 1}), 7LL);

    CASE("star");
    CHECK_EQ(minPartitionDiff({-1, 0, 0, 0}, {1, 5, 2, 2}), 0LL);
    CHECK_EQ(minPartitionDiff({-1, 0, 0, 0}, {0, 1, 1, 1}), 1LL);

    CASE("root not at index 0, parent after child");
    CHECK_EQ(minPartitionDiff({2, 2, -1, 1}, {1, 4, 3, 2}), 2LL);

    CASE("negative and zero values");
    CHECK_EQ(minPartitionDiff({-1, 0, 0}, {-5, 5, 0}), 0LL);
    CHECK_EQ(minPartitionDiff({-1, 0}, {-3, -3}), 0LL);
    CHECK_EQ(minPartitionDiff({-1, 0, 1}, {0, -7, 2}), 5LL);

    CASE("large values");
    CHECK_EQ(minPartitionDiff({-1, 0, 0}, {1000000000, 1000000000, -1000000000}), 1000000000LL);

    CASE("random vs brute force");
    mt19937 rng(1515);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12 + 2;
        auto par = randTree(rng, n, it % 5 == 0);
        int range = (it % 3 == 0) ? 3 : 100;
        bool neg = it % 2;
        vector<int> val(n);
        for (int& x : val) x = (int)(rng() % (range + 1)) - (neg ? range / 2 : 0);
        long long exp = brute(par, val);
        if (minPartitionDiff(par, val) != exp) {
            CHECK_EQ(minPartitionDiff(par, val), exp);
            cout << "      parent: " << th::str(par) << "\n      values: " << th::str(val) << "\n";
            break;
        }
        CHECK(true);
    }

    CASE("deep path, n = 100000");
    {
        auto par = randTree(rng, 100000, true);
        vector<int> val(100000, 1);
        CHECK_EQ(minPartitionDiff(par, val), 0LL);
    }

    TIMED("n = 200000 random tree", 500) {
        auto par = randTree(rng, 200000, false);
        vector<int> val(200000);
        for (int& x : val) x = (int)(rng() % 2000000001) - 1000000000;
        volatile long long r = minPartitionDiff(par, val);
        (void)r;
    }

    return th::summary();
}

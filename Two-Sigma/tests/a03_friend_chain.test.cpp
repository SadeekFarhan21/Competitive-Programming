#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a03_friend_chain.cpp"
#undef int  // in case the solution uses #define int long long

static long long brute(const vector<array<int, 3>>& edges) {
    map<int, map<int, vector<int>>> g;
    for (auto& e : edges) {
        g[e[2]][e[0]].push_back(e[1]);
        g[e[2]][e[1]].push_back(e[0]);
    }
    bool found = false;
    long long bs = 0, bp = 0;
    for (auto& [c, adj] : g) {
        set<int> seen;
        for (auto& [start, _] : adj) {
            if (seen.count(start)) continue;
            long long sz = 0, prod = 1;
            queue<int> q;
            q.push(start);
            seen.insert(start);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                sz++; prod *= u;
                for (int v : adj[u]) if (seen.insert(v).second) q.push(v);
            }
            if (!found || sz > bs || (sz == bs && prod > bp)) { found = true; bs = sz; bp = prod; }
        }
    }
    return bp;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(friendChain({{1, 2, 7}, {2, 3, 7}, {3, 4, 7}}), 24LL);

    CASE("empty input");
    CHECK_EQ(friendChain({}), 0LL);

    CASE("single edge");
    CHECK_EQ(friendChain({{5, 6, 1}}), 30LL);

    CASE("edges 1-2, 2-3, 3-4 in three different companies");
    // company 1: 1-2, company 2: 2-3, company 3: 3-4 -> each size 2; best product 12
    CHECK_EQ(friendChain({{1, 2, 1}, {2, 3, 2}, {3, 4, 3}}), 12LL);

    CASE("edges 1-2, 2-3 in company 1 and 3-4 in company 2");
    CHECK_EQ(friendChain({{1, 2, 1}, {2, 3, 1}, {3, 4, 2}}), 6LL);

    CASE("star-shaped edges in one company");
    CHECK_EQ(friendChain({{1, 2, 9}, {1, 3, 9}, {1, 5, 9}}), 30LL);

    CASE("three small ids vs two large ids");
    CHECK_EQ(friendChain({{1, 2, 1}, {2, 3, 1}, {100, 200, 2}}), 6LL);

    CASE("several groups of two");
    CHECK_EQ(friendChain({{1, 2, 1}, {3, 4, 1}, {2, 5, 2}}), 12LL);

    CASE("two separate groups in one company");
    CHECK_EQ(friendChain({{1, 2, 4}, {3, 4, 4}, {4, 5, 4}}), 60LL);

    CASE("duplicate and reversed edges");
    CHECK_EQ(friendChain({{1, 2, 1}, {2, 1, 1}, {1, 2, 1}, {2, 3, 1}}), 6LL);

    CASE("self-edges");
    CHECK_EQ(friendChain({{7, 7, 1}}), 7LL);
    CHECK_EQ(friendChain({{7, 7, 1}, {2, 3, 1}}), 6LL);

    CASE("triangle of edges");
    CHECK_EQ(friendChain({{1, 2, 1}, {2, 3, 1}, {3, 1, 1}}), 6LL);

    CASE("non-contiguous large ids");
    CHECK_EQ(friendChain({{1000, 2000, 5}, {2000, 3, 5}}), 6000000LL);

    CASE("random inputs");
    mt19937 rng(4);
    for (int it = 0; it < 3000; it++) {
        int m = rng() % 12;
        vector<array<int, 3>> e(m);
        for (auto& x : e) x = {(int)(rng() % 9 + 1), (int)(rng() % 9 + 1), (int)(rng() % 3)};
        long long exp = brute(e);
        if (friendChain(e) != exp) {
            CHECK_EQ(friendChain(e), exp);
            cout << "      input: " << th::str(e) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("2e5 edges over 1000 companies", 2000) {
        vector<array<int, 3>> e;
        for (int i = 0; i < 200000; i++) e.push_back({1, 1, i % 1000});
        e.push_back({1, 2, 0});
        e.push_back({2, 3, 0});
        CHECK_EQ(friendChain(e), 6LL);
    }

    return th::summary();
}

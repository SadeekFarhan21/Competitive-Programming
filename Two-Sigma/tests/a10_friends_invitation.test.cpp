#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a10_friends_invitation.cpp"
#undef int  // in case the solution uses #define int long long

static int brute(const vector<pair<int, int>>& c) {
    map<int, int> id;
    for (auto& [a, b] : c) { id.emplace(a, id.size()); id.emplace(b, id.size()); }
    int n = id.size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for (auto& [a, b] : c) {
            if (((mask >> id[a]) & 1) && ((mask >> id[b]) & 1)) { ok = false; break; }
        }
        if (ok) best = max(best, __builtin_popcount(mask));
    }
    return best;
}

static vector<pair<int, int>> cycle(int n, int base) {
    vector<pair<int, int>> e;
    for (int i = 0; i < n; i++) e.push_back({base + i, base + (i + 1) % n});
    return e;
}
static vector<pair<int, int>> path(int n, int base) {
    vector<pair<int, int>> e;
    for (int i = 0; i + 1 < n; i++) e.push_back({base + i, base + i + 1});
    return e;
}
static vector<pair<int, int>> complete(int n, int base) {
    vector<pair<int, int>> e;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) e.push_back({base + i, base + j});
    return e;
}
static vector<pair<int, int>> petersen(int base) {
    vector<pair<int, int>> e;
    for (int i = 0; i < 5; i++) {
        e.push_back({base + i, base + (i + 1) % 5});          // outer cycle
        e.push_back({base + 5 + i, base + 5 + (i + 2) % 5});  // inner pentagram
        e.push_back({base + i, base + 5 + i});                // spokes
    }
    return e;
}
static vector<pair<int, int>> join(vector<vector<pair<int, int>>> parts) {
    vector<pair<int, int>> e;
    for (auto& p : parts) e.insert(e.end(), p.begin(), p.end());
    return e;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(maxInvite({{1, 2}, {2, 3}, {3, 4}}), 2);

    CASE("empty / single pair");
    CHECK_EQ(maxInvite({}), 0);
    CHECK_EQ(maxInvite({{1, 2}}), 1);

    CASE("star with 4 leaves");
    CHECK_EQ(maxInvite({{0, 1}, {0, 2}, {0, 3}, {0, 4}}), 4);

    CASE("triangle");
    CHECK_EQ(maxInvite(cycle(3, 1)), 1);

    CASE("odd and even cycles");
    CHECK_EQ(maxInvite(cycle(5, 1)), 2);
    CHECK_EQ(maxInvite(cycle(6, 1)), 3);
    CHECK_EQ(maxInvite(cycle(7, 1)), 3);

    CASE("complete graphs");
    CHECK_EQ(maxInvite(complete(5, 1)), 1);
    CHECK_EQ(maxInvite(complete(8, 1)), 1);

    CASE("complete bipartite K_{3,5}");
    {
        vector<pair<int, int>> e;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 5; j++) e.push_back({i, 10 + j});
        CHECK_EQ(maxInvite(e), 5);
    }

    CASE("Petersen graph");
    CHECK_EQ(maxInvite(petersen(0)), 4);

    CASE("duplicate and reversed pairs");
    CHECK_EQ(maxInvite({{1, 2}, {2, 1}, {1, 2}, {2, 3}}), 2);

    CASE("negative and large ids");
    CHECK_EQ(maxInvite({{-5, 1000000}, {1000000, 42}}), 2);

    CASE("triangle + path of 4 + K4, disjoint");
    CHECK_EQ(maxInvite(join({cycle(3, 0), path(4, 10), complete(4, 20)})), 1 + 2 + 1);

    CASE("random inputs, n <= 13");
    mt19937 rng(5);
    for (int it = 0; it < 1500; it++) {
        int n = rng() % 13 + 1;
        int m = rng() % (n * 2 + 1);
        vector<pair<int, int>> e;
        for (int i = 0; i < m; i++) {
            int a = rng() % n, b = rng() % n;
            if (a != b) e.push_back({a, b});
        }
        int exp = brute(e);
        if (maxInvite(e) != exp) {
            CHECK_EQ(maxInvite(e), exp);
            cout << "      input: " << th::str(e) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("30 people: C7 + Petersen + K5 + P8", 3000) {
        CHECK_EQ(maxInvite(join({cycle(7, 0), petersen(100), complete(5, 200), path(8, 300)})), 3 + 4 + 1 + 4);
    }

    TIMED("29 people: odd cycle C27 + a separate pair", 3000) {
        CHECK_EQ(maxInvite(join({cycle(27, 0), {{100, 101}}})), 13 + 1);
    }

    {
        vector<pair<int, int>> e;
        for (int i = 0; i < 20; i++)
            for (int j = i + 1; j < 20; j++)
                if (rng() % 3 == 0) e.push_back({i, j});
        int exp = brute(e);
        auto all = join({e, path(10, 500)});
        TIMED("30 people: random dense 20 + path of 10", 3000) {
            CHECK_EQ(maxInvite(all), exp + 5);
        }
    }

    return th::summary();
}

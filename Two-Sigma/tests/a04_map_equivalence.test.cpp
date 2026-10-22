#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a04_map_equivalence.cpp"
#undef int  // in case the solution uses #define int long long

using Grid = vector<vector<int>>;

static set<vector<pair<int, int>>> regions(const Grid& g) {
    int n = g.size(), m = n ? g[0].size() : 0;
    vector<int> p(n * m);
    iota(p.begin(), p.end(), 0);
    function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (!g[i][j]) continue;
            if (i + 1 < n && g[i + 1][j]) p[f(i * m + j)] = f((i + 1) * m + j);
            if (j + 1 < m && g[i][j + 1]) p[f(i * m + j)] = f(i * m + j + 1);
        }
    map<int, vector<pair<int, int>>> by;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (g[i][j]) by[f(i * m + j)].push_back({i, j});
    set<vector<pair<int, int>>> out;
    for (auto& [_, v] : by) { sort(v.begin(), v.end()); out.insert(v); }
    return out;
}
static int brute(const Grid& a, const Grid& b) {
    auto ra = regions(a), rb = regions(b);
    int c = 0;
    for (auto& r : ra) c += rb.count(r);
    return c;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(countMatchingRegions({{1, 1, 0}, {0, 0, 1}}, {{1, 1, 0}, {0, 0, 0}}), 1);

    CASE("Map Equivalence prompt examples");
    CHECK_EQ(countMatchingRegions({{1, 1, 1}, {1, 0, 0}, {1, 0, 0}}, {{1, 1, 1}, {1, 0, 0}, {1, 0, 1}}), 1);
    CHECK_EQ(countMatchingRegions({{1, 1, 1}, {1, 0, 1}, {1, 0, 0}}, {{1, 1, 1}, {1, 0, 0}, {1, 0, 1}}), 0);
    CHECK_EQ(countMatchingRegions({{0, 0, 1}, {0, 1, 1}, {1, 0, 0}}, {{0, 0, 1}, {0, 1, 1}, {1, 0, 1}}), 1);

    CASE("empty grids");
    CHECK_EQ(countMatchingRegions({}, {}), 0);
    CHECK_EQ(countMatchingRegions({{}}, {{}}), 0);

    CASE("all zeros");
    CHECK_EQ(countMatchingRegions({{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}), 0);

    CASE("identical checkerboard grids");
    {
        Grid g = {{1, 0, 1}, {0, 1, 0}, {1, 0, 1}};
        CHECK_EQ(countMatchingRegions(g, g), 5);
    }

    CASE("A has one cell, B has that cell plus a neighbour");
    CHECK_EQ(countMatchingRegions({{1, 0}, {0, 0}}, {{1, 1}, {0, 0}}), 0);

    CASE("A has two cells, B has one of them");
    CHECK_EQ(countMatchingRegions({{1, 1}, {0, 0}}, {{1, 0}, {0, 0}}), 0);

    CASE("same shape shifted by one column");
    CHECK_EQ(countMatchingRegions({{1, 1, 0}}, {{0, 1, 1}}), 0);

    CASE("A row of three ones, B with middle zero");
    CHECK_EQ(countMatchingRegions({{1, 1, 1}}, {{1, 0, 1}}), 0);

    CASE("diagonal ones");
    CHECK_EQ(countMatchingRegions({{1, 0}, {0, 1}}, {{1, 0}, {0, 0}}), 1);

    CASE("A diagonal ones, B L-shape");
    CHECK_EQ(countMatchingRegions({{1, 0}, {0, 1}}, {{1, 1}, {0, 1}}), 0);

    CASE("3 x 4 grids differing in one cell");
    {
        Grid a = {{1, 1, 0, 1},
                  {0, 0, 0, 1},
                  {1, 0, 1, 1}};
        Grid b = {{1, 1, 0, 1},
                  {0, 0, 0, 1},
                  {1, 1, 1, 1}};
        CHECK_EQ(countMatchingRegions(a, b), 1);
    }

    CASE("ring shape with hole");
    {
        Grid r = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
        Grid filled = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
        CHECK_EQ(countMatchingRegions(r, r), 1);
        CHECK_EQ(countMatchingRegions(r, filled), 0);
    }

    CASE("random grids up to 6 x 6");
    mt19937 rng(7);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 6 + 1, m = rng() % 6 + 1;
        Grid a(n, vector<int>(m)), b(n, vector<int>(m));
        int dens = rng() % 3 + 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) {
                a[i][j] = (int)(rng() % 4) < dens;
                b[i][j] = (rng() % 6 == 0) ? !a[i][j] : a[i][j];
            }
        int exp = brute(a, b);
        if (countMatchingRegions(a, b) != exp) {
            CHECK_EQ(countMatchingRegions(a, b), exp);
            cout << "      A: " << th::str(a) << "\n      B: " << th::str(b) << "\n";
            break;
        }
        CHECK(true);
    }

    {
        int n = 1000;
        Grid a(n, vector<int>(n)), b(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                a[i][j] = rng() % 2;
                b[i][j] = (rng() % 50 == 0) ? !a[i][j] : a[i][j];
            }
        int exp = brute(a, b);
        TIMED("1000 x 1000 grids", 3000) {
            CHECK_EQ(countMatchingRegions(a, b), exp);
        }
        Grid snake(n, vector<int>(n, 1));
        TIMED("1000 x 1000 all ones", 3000) {
            CHECK_EQ(countMatchingRegions(snake, snake), 1);
        }
    }

    return th::summary();
}

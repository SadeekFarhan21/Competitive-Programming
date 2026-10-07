#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c27_nearest_rook.cpp"
#undef int  // in case the solution uses #define int long long

static vector<string> brute(const vector<int>& x, const vector<int>& y,
                            const vector<string>& names, const vector<string>& queries) {
    vector<string> out;
    for (const string& q : queries) {
        int i = find(names.begin(), names.end(), q) - names.begin();
        long long bestD = LLONG_MAX;
        string best = "NONE";
        for (int j = 0; j < (int)x.size(); j++) {
            if (j == i || (x[j] != x[i] && y[j] != y[i])) continue;
            long long d = llabs((long long)x[j] - x[i]) + llabs((long long)y[j] - y[i]);
            if (d < bestD || (d == bestD && names[j] < best)) {
                bestD = d;
                best = names[j];
            }
        }
        out.push_back(best);
    }
    return out;
}

using VS = vector<string>;

int main() {
    CASE("prompt example");
    CHECK_EQ(nearestRook({1, 1, 5}, {1, 4, 1}, {"a", "b", "c"}, {"a", "b"}), VS({"b", "a"}));
    CHECK_EQ(nearestRook({1, 1, 5}, {1, 4, 1}, {"a", "b", "c"}, {"c"}), VS({"a"}));

    CASE("three points");
    CHECK_EQ(nearestRook({3, 2, 1}, {3, 2, 3}, {"c1", "c2", "c3"}, {"c1", "c2", "c3"}),
             VS({"c3", "NONE", "c1"}));

    CASE("single point; no shared row or column");
    CHECK_EQ(nearestRook({0}, {0}, {"solo"}, {"solo"}), VS({"NONE"}));
    CHECK_EQ(nearestRook({0, 1}, {0, 1}, {"p", "q"}, {"p", "q"}), VS({"NONE", "NONE"}));

    CASE("equal distances");
    CHECK_EQ(nearestRook({0, 0, 2, 0}, {0, 2, 0, -2}, {"q", "zz", "aa", "mm"}, {"q"}), VS({"aa"}));
    CHECK_EQ(nearestRook({5, 5, 5}, {0, 3, -3}, {"q", "b", "a"}, {"q"}), VS({"a"}));

    CASE("different distances");
    CHECK_EQ(nearestRook({0, 0, 0}, {0, 1, 2}, {"q", "z", "a"}, {"q"}), VS({"z"}));

    CASE("two points at the same coordinate");
    CHECK_EQ(nearestRook({4, 4, 4}, {4, 4, 5}, {"q", "dup", "a"}, {"q", "dup"}), VS({"dup", "q"}));

    CASE("negative and large coordinates");
    CHECK_EQ(nearestRook({-1000000000, 1000000000, -1000000000}, {7, 7, -1000000000},
                         {"l", "r", "d"}, {"l", "r", "d"}),
             VS({"d", "l", "l"}));

    CASE("repeated queries");
    CHECK_EQ(nearestRook({1, 1}, {1, 2}, {"a", "b"}, {"a", "a", "b"}), VS({"b", "b", "a"}));

    CASE("random, n <= 15");
    mt19937 rng(280);
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 15 + 1;
        int range = (it % 2 == 0) ? 3 : 10;
        vector<int> x(n), y(n);
        vector<string> names;
        set<string> used;
        for (int i = 0; i < n; i++) {
            x[i] = (int)(rng() % (2 * range + 1)) - range;
            y[i] = (int)(rng() % (2 * range + 1)) - range;
            string s;
            do {
                s = string(1, 'a' + rng() % 6) + (rng() % 2 ? string(1, 'a' + rng() % 6) : "");
            } while (used.count(s));
            used.insert(s);
            names.push_back(s);
        }
        vector<string> q = names;
        shuffle(q.begin(), q.end(), rng);
        auto got = nearestRook(x, y, names, q);
        auto exp = brute(x, y, names, q);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      x: " << th::str(x) << "\n      y: " << th::str(y) << "\n      names: " << th::str(names)
                 << "\n      queries: " << th::str(q) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 100000, 50 distinct x, 100000 queries", 2000) {
        int n = 100000;
        vector<int> x(n), y(n);
        vector<string> names(n);
        for (int i = 0; i < n; i++) {
            x[i] = rng() % 50;
            y[i] = rng() % 1000000;
            names[i] = "p" + to_string(i);
        }
        auto r = nearestRook(x, y, names, names);
        CHECK_EQ((int)r.size(), n);
    }

    TIMED("n = 100000, all points at one coordinate", 2000) {
        int n = 100000;
        vector<int> x(n, 7), y(n, 7);
        vector<string> names(n);
        for (int i = 0; i < n; i++) names[i] = "p" + to_string(i);
        auto r = nearestRook(x, y, names, names);
        CHECK_EQ((int)r.size(), n);
        if ((int)r.size() == n) {
            CHECK_EQ(r[0], string("p1"));
            CHECK_EQ(r[5], string("p0"));
        }
    }

    return th::summary();
}

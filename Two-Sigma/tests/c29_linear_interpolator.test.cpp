#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c29_linear_interpolator.cpp"
#undef int  // in case the solution uses #define int long long

// exact answer as a fraction num / run, then one rounding to double
static double brute(const vector<int>& xs, const vector<int>& ys, int x) {
    int n = xs.size();
    for (int i = 0; i < n; i++) {
        if (xs[i] == x) return ys[i];
    }
    for (int i = 0; i + 1 < n; i++) {
        if (xs[i] < x && x < xs[i + 1]) {
            __int128 run = (__int128)xs[i + 1] - xs[i];
            __int128 num = (__int128)ys[i] * run + ((__int128)x - xs[i]) * ((__int128)ys[i + 1] - ys[i]);
            return (double)((long double)num / (long double)run);
        }
    }
    return NAN;
}

// doubles near 2^31 only carry ~6 decimals, so the tolerance scales with the y-values
static double tolerance(const vector<int>& ys) {
    double scale = 1.0;
    for (int y : ys) scale = max(scale, fabs((double)y));
    return 1e-9 + 1e-12 * scale;
}

static void checkAll(const vector<int>& xs, const vector<int>& ys, const vector<int>& queries) {
    vector<double> got = interpolate(xs, ys, queries);
    CHECK_EQ(got.size(), queries.size());
    if (got.size() != queries.size()) return;
    double tol = tolerance(ys);
    for (size_t i = 0; i < queries.size(); i++) {
        double exp = brute(xs, ys, queries[i]);
        if (!(fabs(got[i] - exp) <= tol)) {
            th::report(false, __FILE__, __LINE__,
                       "query x = " + th::str(queries[i]) + "\n      got:      " + th::str(got[i]) +
                           "\n      expected: " + th::str(exp) + "\n      xs: " + th::str(xs) +
                           "\n      ys: " + th::str(ys));
            return;
        }
    }
    CHECK(true);
}

int main() {
    CASE("prompt-style example");
    checkAll({0, 10, 20}, {0, 100, 0}, {0, 5, 10, 15, 20});

    CASE("two points");
    checkAll({1, 3}, {1, 5}, {1, 2, 3});

    CASE("exact matches return y exactly, including the last x");
    {
        vector<int> xs = {-5, 0, 2, 9}, ys = {7, -3, 11, 4};
        vector<double> got = interpolate(xs, ys, {9, -5, 2, 0, 9});
        CHECK_EQ(got, vector<double>({4, 7, 11, -3, 4}));
    }
    {
        // the last x falls in the last segment: y must come out exactly (slope * dx forms can miss it)
        vector<int> xs = {-2000000000, 2000000000}, ys = {-1999999999, 2147483647};
        vector<double> got = interpolate(xs, ys, {2000000000, -2000000000});
        CHECK_EQ(got, vector<double>({2147483647.0, -1999999999.0}));
    }

    CASE("unsorted queries, negative slopes");
    checkAll({-100, -40, 10, 35}, {50, -70, -70, 30}, {30, -100, -70, -40, 0, 10, 20, -55, 30});

    CASE("fractional answers");
    checkAll({0, 3, 10, 17}, {0, 1, 2, -5}, {1, 2, 4, 5, 6, 8, 11, 12, 16});

    CASE("overflow: (x - x1) * (y2 - y1) needs more than 64 bits");
    checkAll({INT_MIN, INT_MAX}, {INT_MIN, INT_MAX}, {INT_MIN, -1, 0, 1, 123456789, -987654321, INT_MAX});
    checkAll({-2000000000, 2000000000}, {2000000000, -2000000000}, {-1999999999, 0, 7, 1999999999});
    checkAll({INT_MIN, 0, INT_MAX}, {INT_MAX, INT_MIN, INT_MAX}, {INT_MIN + 1, -1, 1, INT_MAX - 1});

    CASE("random vs brute force");
    mt19937 rng(929);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 10 + 2;
        bool huge = it % 3 == 0;
        long long span = huge ? 4294967295LL : 60;
        long long lo = huge ? INT_MIN : -30;
        set<long long> pick;
        while ((int)pick.size() < n) pick.insert(lo + (long long)(rng() % (span + 1)));
        vector<int> xs(pick.begin(), pick.end()), ys(n);
        for (int& y : ys) y = (int)(lo + (long long)(rng() % (span + 1)));
        vector<int> queries(rng() % 20 + 1);
        for (int& x : queries) {
            if (rng() % 4 == 0) {
                x = xs[rng() % n];
            } else {
                x = (int)(xs[0] + (long long)(rng() % ((long long)xs[n - 1] - xs[0] + 1)));
            }
        }
        int before = th::failed;
        checkAll(xs, ys, queries);
        if (th::failed != before) break;
    }

    TIMED("n = q = 200000, unsorted queries", 500) {
        int n = 200000, q = 200000;
        vector<int> xs(n), ys(n), queries(q);
        for (int i = 0; i < n; i++) {
            xs[i] = -1000000000 + i * 10000;
            ys[i] = (int)(rng() % 2000001) - 1000000;
        }
        for (int& x : queries) x = xs[0] + (int)(rng() % ((long long)xs[n - 1] - xs[0] + 1));
        vector<double> got = interpolate(xs, ys, queries);
        CHECK_EQ(got.size(), (size_t)q);
    }

    return th::summary();
}

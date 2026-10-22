#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c21_stock_prediction.cpp"
#undef int  // in case the solution uses #define int long long

static int brute(const vector<int>& p, int day) {
    int n = p.size(), i = day - 1;
    if (i < 0 || i >= n) return -1;
    for (int d = 1; d < n; d++) {
        if (i - d >= 0 && p[i - d] < p[i]) return i - d + 1;
        if (i + d < n && p[i + d] < p[i]) return i + d + 1;
    }
    return -1;
}

int main() {
    vector<int> p = {5, 6, 8, 4, 9, 10, 8, 3, 6, 4};

    CASE("prompt example");
    CHECK_EQ(predictAnswer(p, 5), 4);

    CASE("prompt prices, every day");
    //                 day: 1  2  3  4  5  6  7  8   9  10
    vector<int> expected = {4, 1, 2, 8, 4, 5, 8, -1, 8, 8};
    for (int d = 1; d <= 10; d++) {
        CHECK_EQ(predictAnswer(p, d), expected[d - 1]);
    }
    CHECK_EQ(predictAnswers(p, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), expected);

    CASE("equally near on both sides");
    CHECK_EQ(predictAnswer({1, 5, 1}, 2), 1);
    CHECK_EQ(predictAnswer({3, 1, 9, 2}, 3), 2);

    CASE("equal prices");
    CHECK_EQ(predictAnswer({4, 4, 4}, 2), -1);
    CHECK_EQ(predictAnswer({4, 4, 3}, 1), 3);

    CASE("query the minimum");
    CHECK_EQ(predictAnswer({2, 1, 3}, 2), -1);

    CASE("single day");
    CHECK_EQ(predictAnswer({7}, 1), -1);

    CASE("out of range days");
    CHECK_EQ(predictAnswer(p, 0), -1);
    CHECK_EQ(predictAnswer(p, 11), -1);
    CHECK_EQ(predictAnswer(p, -3), -1);

    CASE("mixed prices");
    CHECK_EQ(predictAnswer({1, 2, 8, 9, 1}, 4), 3);

    CASE("random, n <= 15");
    mt19937 rng(7);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 15 + 1;
        vector<int> a(n);
        int range = (it % 2) ? 4 : 100;
        for (int& x : a) x = rng() % range;
        vector<int> q;
        for (int d = 0; d <= n + 1; d++) q.push_back(d);
        vector<int> exp;
        for (int d : q) exp.push_back(brute(a, d));
        auto got = predictAnswers(a, q);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      prices: " << th::str(a) << "\n      queries: " << th::str(q) << "\n";
            break;
        }
        int d = rng() % (n + 2);
        CHECK_EQ(predictAnswer(a, d), brute(a, d));
    }

    TIMED("n = 200000, q = 200000, flat prices with one dip", 1000) {
        int n = 200000;
        vector<int> a(n), q(n);
        for (int i = 0; i < n; i++) {
            a[i] = 5;
            q[i] = i + 1;
        }
        a[n - 1] = 1;
        auto r = predictAnswers(a, q);
        CHECK_EQ((int)r.size(), n);
        if ((int)r.size() == n) {
            CHECK_EQ(r[0], n);
            CHECK_EQ(r[n - 1], -1);
        }
    }

    return th::summary();
}

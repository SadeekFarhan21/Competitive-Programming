#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "b17_window_drawdown.cpp"
#undef int  // in case the solution uses #define int long long

using V = vector<long long>;

static V brute(const vector<int>& a, int k) {
    V res;
    for (size_t i = 0; i + k <= a.size(); i++) {
        long long best = 0;
        for (size_t x = i; x < i + k; x++)
            for (size_t y = x + 1; y < i + k; y++) best = max(best, (long long)a[x] - a[y]);
        res.push_back(best);
    }
    return res;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(windowDrawdown({1, 9, 6, 7, 5, 8}, 3), V({3, 3, 2, 2}));

    CASE("k = 1 -> all zeros");
    CHECK_EQ(windowDrawdown({5, 1, 4}, 1), V({0, 0, 0}));

    CASE("k = n -> same as A01");
    CHECK_EQ(windowDrawdown({1, 9, 6, 7, 5, 8}, 6), V({4}));

    CASE("single element");
    CHECK_EQ(windowDrawdown({7}, 1), V({0}));

    CASE("rising prices");
    CHECK_EQ(windowDrawdown({1, 2, 3, 4, 5}, 2), V({0, 0, 0, 0}));

    CASE("falling prices");
    CHECK_EQ(windowDrawdown({10, 7, 4, 1}, 2), V({3, 3, 3}));
    CHECK_EQ(windowDrawdown({10, 7, 4, 1}, 3), V({6, 6}));

    CASE("window max is not the peak that matters");
    // in [9, 1, 20, 18] the max is 20 but the biggest drop is 9 -> 1
    CHECK_EQ(windowDrawdown({9, 1, 20, 18, 30}, 4), V({8, 2}));

    CASE("peak leaves the window");
    CHECK_EQ(windowDrawdown({100, 1, 5, 4, 3}, 3), V({99, 1, 2}));

    CASE("large values");
    CHECK_EQ(windowDrawdown({1000000000, 1, 1000000000}, 2), V({999999999, 0}));

    CASE("random vs brute force");
    mt19937 rng(1717);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 15 + 1;
        int k = rng() % n + 1;
        int range = (it % 3 == 0) ? 5 : 1000;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % range) + 1;
        V exp = brute(a, k);
        if (windowDrawdown(a, k) != exp) {
            CHECK_EQ(windowDrawdown(a, k), exp);
            cout << "      k: " << k << "  prices: " << th::str(a) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 1000000, k = 500000", 500) {
        vector<int> a(1000000);
        for (int& x : a) x = (int)(rng() % 1000000000) + 1;
        volatile size_t r = windowDrawdown(a, 500000).size();
        (void)r;
    }

    return th::summary();
}

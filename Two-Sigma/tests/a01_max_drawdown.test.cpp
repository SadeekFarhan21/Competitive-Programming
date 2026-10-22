#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a01_max_drawdown.cpp"
#undef int  // in case the solution uses #define int long long

static long long brute(const vector<int>& a) {
    long long best = 0;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = i + 1; j < a.size(); j++) best = max(best, (long long)a[i] - a[j]);
    return best;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(maxDrawdown({1, 9, 6, 7, 5, 8}), 4LL);

    CASE("empty and single");
    CHECK_EQ(maxDrawdown({}), 0LL);
    CHECK_EQ(maxDrawdown({5}), 0LL);

    CASE("never declines -> 0");
    CHECK_EQ(maxDrawdown({1, 2, 3, 4}), 0LL);
    CHECK_EQ(maxDrawdown({3, 3, 3}), 0LL);

    CASE("strictly decreasing");
    CHECK_EQ(maxDrawdown({10, 7, 4, 1}), 9LL);

    CASE("peak must come before trough");
    CHECK_EQ(maxDrawdown({1, 10}), 0LL);
    CHECK_EQ(maxDrawdown({2, 1, 10, 9}), 1LL);

    CASE("later, lower peak gives the bigger drop");
    CHECK_EQ(maxDrawdown({10, 8, 20, 19, 9, 1}), 19LL);
    CHECK_EQ(maxDrawdown({100, 90, 5, 50, 1}), 99LL);

    CASE("new high after the trough doesn't reset the answer");
    CHECK_EQ(maxDrawdown({50, 10, 60, 55}), 40LL);

    CASE("large values");
    CHECK_EQ(maxDrawdown({1000000000, 1}), 999999999LL);

    CASE("random vs brute force");
    mt19937 rng(1414);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 15;
        int range = (it % 3 == 0) ? 5 : 1000;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % range) + 1;
        long long exp = brute(a);
        if (maxDrawdown(a) != exp) {
            CHECK_EQ(maxDrawdown(a), exp);
            cout << "      input: " << th::str(a) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 1000000", 500) {
        vector<int> a(1000000);
        for (int& x : a) x = (int)(rng() % 1000000000) + 1;
        volatile long long r = maxDrawdown(a);
        (void)r;
    }

    return th::summary();
}

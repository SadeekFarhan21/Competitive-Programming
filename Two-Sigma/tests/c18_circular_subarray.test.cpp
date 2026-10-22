#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c18_circular_subarray.cpp"
#undef int  // in case the solution uses #define int long long

static long long brute(const vector<int>& a) {
    int n = a.size();
    long long best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int len = 1; len <= n; len++) {
            s += a[(i + len - 1) % n];
            best = max(best, s);
        }
    }
    return best;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(maxCircularSubarray({5, -3, 5}), 10LL);

    CASE("small examples");
    CHECK_EQ(maxCircularSubarray({1, -2, 3, -2}), 3LL);
    CHECK_EQ(maxCircularSubarray({-3, -2, -3}), -2LL);

    CASE("single element");
    CHECK_EQ(maxCircularSubarray({7}), 7LL);
    CHECK_EQ(maxCircularSubarray({-7}), -7LL);
    CHECK_EQ(maxCircularSubarray({0}), 0LL);

    CASE("all negative");
    CHECK_EQ(maxCircularSubarray({-1, -1, -1}), -1LL);
    CHECK_EQ(maxCircularSubarray({-5, -1, -8, -2}), -1LL);

    CASE("all positive -> whole array");
    CHECK_EQ(maxCircularSubarray({1, 2, 3, 4}), 10LL);

    CASE("answer wraps around");
    CHECK_EQ(maxCircularSubarray({8, -1, -100, 3, 4}), 15LL);
    CHECK_EQ(maxCircularSubarray({3, -1, 2, -1}), 4LL);
    CHECK_EQ(maxCircularSubarray({2, -2, 2, 7, 8, 0}), 19LL);

    CASE("answer does not wrap");
    CHECK_EQ(maxCircularSubarray({-2, 4, 5, -9, -1}), 9LL);

    CASE("zeros and negatives");
    CHECK_EQ(maxCircularSubarray({0, -1, 0}), 0LL);

    CASE("large values");
    CHECK_EQ(maxCircularSubarray({INT_MAX, INT_MAX, INT_MIN, INT_MAX}), 3LL * INT_MAX);

    CASE("random vs brute force");
    mt19937 rng(918);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 12 + 1;
        int range = (it % 3 == 0) ? 5 : 100;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % (2 * range + 1)) - range;
        long long got = maxCircularSubarray(a), exp = brute(a);
        if (got != exp) {
            CHECK_EQ(maxCircularSubarray(a), exp);
            cout << "      input: " << th::str(a) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 1000000", 500) {
        vector<int> a(1000000);
        for (int& x : a) x = (int)(rng() % 20001) - 10000;
        volatile long long r = maxCircularSubarray(a);
        (void)r;
    }

    return th::summary();
}

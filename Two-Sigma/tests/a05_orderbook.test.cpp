#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a05_orderbook.cpp"
#undef int  // in case the solution uses #define int long long

static int brute(const vector<vector<int>>& orders) {
    vector<array<long long, 3>> book;  // price, amount, type
    for (const auto& o : orders) {
        long long amount = o[1];
        int type = o[2];
        while (amount > 0) {
            int best = -1;
            for (int i = 0; i < (int)book.size(); i++) {
                if (book[i][2] == type || book[i][1] == 0) continue;
                bool ok = (type == 0) ? book[i][0] <= o[0] : book[i][0] >= o[0];
                if (!ok) continue;
                if (best == -1 || (type == 0 ? book[i][0] < book[best][0] : book[i][0] > book[best][0])) best = i;
            }
            if (best == -1) break;
            long long take = min(amount, book[best][1]);
            amount -= take;
            book[best][1] -= take;
        }
        if (amount > 0) book.push_back({o[0], amount, type});
    }
    long long total = 0;
    for (auto& b : book) total += b[1];
    return (int)(total % 1000000007);
}

using VVI = vector<vector<int>>;

int main() {
    CASE("prompt example");
    CHECK_EQ(getNumberOfBacklogOrders({{10, 5, 0}, {15, 2, 1}, {25, 1, 1}, {30, 4, 0}}), 6);

    CASE("amounts near 1e9");
    CHECK_EQ(getNumberOfBacklogOrders({{7, 1000000000, 1}, {15, 3, 0}, {5, 999999995, 0}, {5, 1, 1}}), 999999984);

    CASE("empty");
    CHECK_EQ(getNumberOfBacklogOrders({}), 0);

    CASE("single orders");
    CHECK_EQ(getNumberOfBacklogOrders({{5, 3, 0}}), 3);
    CHECK_EQ(getNumberOfBacklogOrders({{5, 3, 1}}), 3);

    CASE("equal prices match");
    CHECK_EQ(getNumberOfBacklogOrders({{5, 3, 0}, {5, 3, 1}}), 0);
    CHECK_EQ(getNumberOfBacklogOrders({{5, 3, 1}, {5, 2, 0}}), 1);

    CASE("buy price below sell price");
    CHECK_EQ(getNumberOfBacklogOrders({{4, 3, 0}, {5, 3, 1}}), 6);

    CASE("one buy against several sells");
    CHECK_EQ(getNumberOfBacklogOrders({{30, 5, 1}, {20, 1, 1}, {10, 1, 1}, {25, 3, 0}}), 6);
    CHECK_EQ(getNumberOfBacklogOrders({{30, 5, 1}, {20, 1, 1}, {10, 1, 1}, {25, 3, 0}, {25, 1, 1}}), 5);

    CASE("one sell against several buys");
    CHECK_EQ(getNumberOfBacklogOrders({{10, 2, 0}, {20, 2, 0}, {15, 3, 1}}), 3);
    CHECK_EQ(getNumberOfBacklogOrders({{10, 2, 0}, {20, 2, 0}, {15, 3, 1}, {16, 1, 0}}), 2);

    CASE("three buys of 1e9");
    CHECK_EQ(getNumberOfBacklogOrders({{1, 1000000000, 0}, {2, 1000000000, 0}, {3, 1000000000, 0}}),
             (int)(3000000000LL % 1000000007));

    CASE("random, n < 20");
    mt19937 rng(1801);
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 20;
        VVI o(n);
        for (auto& v : o) {
            int amt = (it % 4 == 0) ? (int)(rng() % 1000000000 + 1) : (int)(rng() % 6 + 1);
            v = {(int)(rng() % 8 + 1), amt, (int)(rng() % 2)};
        }
        int got = getNumberOfBacklogOrders(o), exp = brute(o);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      input: " << th::str(o) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 100000", 1000) {
        VVI o(100000);
        for (auto& v : o) v = {(int)(rng() % 1000 + 1), (int)(rng() % 1000000000 + 1), (int)(rng() % 2)};
        volatile int r = getNumberOfBacklogOrders(o);
        (void)r;
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a08_ipo_allocation.cpp"
#undef int  // in case the solution uses #define int long long

using V = vector<int>;

// Literal simulation: pass after pass over the tied group, one share each.
static V brute(const vector<array<int, 4>>& bids, int total) {
    map<int, vector<array<int, 4>>, greater<>> groups;
    for (auto& b : bids) groups[b[1]].push_back(b);
    long long left = total;
    V none;
    for (auto& [price, g] : groups) {
        sort(g.begin(), g.end(), [](auto& x, auto& y) { return make_pair(x[3], x[0]) < make_pair(y[3], y[0]); });
        vector<long long> got(g.size(), 0);
        bool any = true;
        while (left > 0 && any) {
            any = false;
            for (size_t k = 0; k < g.size() && left > 0; k++) {
                if (got[k] < g[k][2]) { got[k]++; left--; any = true; }
            }
        }
        for (size_t k = 0; k < g.size(); k++) if (got[k] == 0) none.push_back(g[k][0]);
    }
    sort(none.begin(), none.end());
    return none;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(unallocatedBidders({{1, 5, 5, 0}, {2, 7, 8, 1}, {3, 7, 1, 5}, {4, 10, 2, 2}}, 3), V({1, 3}));

    CASE("empty / no supply");
    CHECK_EQ(unallocatedBidders({}, 10), V({}));
    CHECK_EQ(unallocatedBidders({{1, 5, 1, 0}, {2, 6, 1, 0}}, 0), V({1, 2}));

    CASE("one bidder at the top price is capped by supply");
    CHECK_EQ(unallocatedBidders({{1, 10, 100, 0}, {2, 9, 1, 0}}, 50), V({2}));

    CASE("exact fill");
    CHECK_EQ(unallocatedBidders({{1, 10, 3, 0}, {2, 9, 2, 0}, {3, 8, 1, 0}}, 5), V({3}));

    CASE("partial fill, everyone gets something");
    CHECK_EQ(unallocatedBidders({{1, 10, 3, 0}, {2, 9, 2, 0}}, 100), V({}));

    CASE("round-robin, supply runs out mid-pass");
    CHECK_EQ(unallocatedBidders({{1, 5, 9, 3}, {2, 5, 9, 1}, {3, 5, 9, 2}}, 2), V({1}));

    CASE("filled bidders leave the rotation");
    CHECK_EQ(unallocatedBidders({{1, 5, 1, 0}, {2, 5, 5, 1}, {3, 1, 1, 0}}, 7), V({}));
    CHECK_EQ(unallocatedBidders({{1, 5, 1, 0}, {2, 5, 5, 1}, {3, 1, 1, 0}}, 5), V({3}));

    CASE("tied timestamps ordered by id");
    CHECK_EQ(unallocatedBidders({{9, 5, 3, 7}, {4, 5, 3, 7}}, 1), V({9}));

    CASE("random vs brute force");
    mt19937 rng(1616);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 10;
        vector<array<int, 4>> bids(n);
        V ids(n);
        iota(ids.begin(), ids.end(), 0);
        shuffle(ids.begin(), ids.end(), rng);
        for (int k = 0; k < n; k++) bids[k] = {ids[k], (int)(rng() % 4), (int)(rng() % 5 + 1), (int)(rng() % 4)};
        int total = rng() % 25;
        V exp = brute(bids, total);
        if (unallocatedBidders(bids, total) != exp) {
            CHECK_EQ(unallocatedBidders(bids, total), exp);
            cout << "      total: " << total << "\n";
            for (auto& b : bids) cout << "      bid: " << th::str(V(b.begin(), b.end())) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 100000, supply = 1000000, one big tie", 500) {
        vector<array<int, 4>> bids(100000);
        for (int k = 0; k < 100000; k++) bids[k] = {k, 7, (int)(rng() % 30 + 1), (int)(rng() % 1000)};
        volatile size_t r = unallocatedBidders(bids, 1000000).size();
        (void)r;
    }

    return th::summary();
}

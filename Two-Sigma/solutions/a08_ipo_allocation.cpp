// Reference solution for A08 (Shares / IPO Allocation). Spoilers.
//
// Key ideas:
//   1. Sort ONCE: price high -> low, then timestamp early -> late, then id. Now every
//      price group is a contiguous block, already in round-robin order.
//   2. Walk the groups from the top. Inside a group, use a queue of (bidder, shares still
//      wanted): pop the front, give it 1 share, and push it to the back if it still wants
//      more. A filled bidder simply isn't pushed back. A lone bidder is the same loop.
//   3. Stop as soon as the supply hits 0 (it can run out mid-pass).
//   4. Anyone who got 0 shares goes into the answer, sorted by id.
//
// Complexity: O(n log n + totalShares) time, O(n) space.
#include <bits/stdc++.h>
using namespace std;

enum { ID, PRICE, SHARES, TIME };  // positions inside one bid

// highest price first, then earliest timestamp, then smallest id
bool allocationOrder(const array<int, 4>& a, const array<int, 4>& b) {
    if (a[PRICE] != b[PRICE]) return a[PRICE] > b[PRICE];
    if (a[TIME] != b[TIME]) return a[TIME] < b[TIME];
    return a[ID] < b[ID];
}

// End (exclusive) of the block of bids that share sorted[start]'s price.
size_t groupEnd(const vector<array<int, 4>>& sorted, size_t start) {
    size_t end = start;
    while (end < sorted.size() && sorted[end][PRICE] == sorted[start][PRICE]) {
        end++;
    }
    return end;
}

// Round-robin over sorted[start, end): one share per turn until the group is full or
// sharesLeft hits 0. Adds the ids that received nothing to gotNothing.
void allocateGroup(const vector<array<int, 4>>& sorted, size_t start, size_t end,
                   long long& sharesLeft, vector<int>& gotNothing) {
    deque<pair<size_t, long long>> turn;  // (index into sorted, shares still wanted)
    vector<long long> received(end - start, 0);
    for (size_t k = start; k < end; k++) {
        turn.push_back({k, sorted[k][SHARES]});
    }
    while (sharesLeft > 0 && !turn.empty()) {
        auto [k, wanted] = turn.front();
        turn.pop_front();
        received[k - start]++;
        sharesLeft--;
        if (wanted > 1) {
            turn.push_back({k, wanted - 1});  // not full yet: back of the line
        }
    }
    for (size_t k = start; k < end; k++) {
        if (received[k - start] == 0) {
            gotNothing.push_back(sorted[k][ID]);
        }
    }
}

vector<int> unallocatedBidders(const vector<array<int, 4>>& bids, int totalShares) {
    vector<array<int, 4>> sorted = bids;
    sort(sorted.begin(), sorted.end(), allocationOrder);  // the one global sort

    long long sharesLeft = totalShares;
    vector<int> gotNothing;
    for (size_t start = 0; start < sorted.size();) {
        size_t end = groupEnd(sorted, start);
        allocateGroup(sorted, start, end, sharesLeft, gotNothing);
        start = end;
    }

    sort(gotNothing.begin(), gotNothing.end());
    return gotNothing;
}

// A08. IPO Share Allocation
//
// bids[i] = [id, price, shares, timestamp]. totalShares shares are on offer.
// Allocate them like this:
//   - Process price groups from the highest bid price to the lowest.
//   - A group with one bidder: give it min(requested, remaining supply).
//   - A group with several bidders: order them by timestamp, then hand out shares
//     round-robin, one share per active bidder per pass. A bidder whose request is
//     filled leaves the rotation.
//   - Stop when the supply runs out or every bidder has been processed.
// Return the ids of the bidders who received no shares at all, in ascending order.
//
// Example: totalShares = 3,
//   bids = [[1, 5, 5, 0], [2, 7, 8, 1], [3, 7, 1, 5], [4, 10, 2, 2]]
//   price 10: bidder 4 gets 2 (1 left).
//   price 7: round-robin by timestamp -> bidder 2 gets 1, supply is gone.
//   Bidders 3 and 1 got nothing -> [1, 3].
//
// Rules the tests assume:
//   - Ids are unique. Two bidders in a group with the same timestamp are ordered by id.
//   - Supply can run out mid-pass: the bidders later in that pass get nothing more.
//   - Every bid requests at least 1 share.
//
// Input:  T, then T test cases, each: n and totalShares, then n lines "id price shares timestamp".
// Output: one line per test case: the number of unallocated bidders, then their ids.
// Constraints: 0 <= n <= 1e5, sum of n <= 2e5, 0 <= totalShares <= 1e6 (sum over tests <= 2e6),
//              0 <= id, price, timestamp <= 1e9, 1 <= shares <= 1e9.
#include <bits/stdc++.h>
using namespace std;

vector<int> unallocatedBidders(const vector<array<int, 4>>& bids, int totalShares) {
    // your code here
    return {};
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, total;
        cin >> n >> total;
        vector<array<int, 4>> bids(n);
        for (auto& b : bids) {
            cin >> b[0] >> b[1] >> b[2] >> b[3];
        }
        vector<int> res = unallocatedBidders(bids, total);
        cout << res.size();
        for (int id : res) {
            cout << " " << id;
        }
        cout << "\n";
    }
}
#endif

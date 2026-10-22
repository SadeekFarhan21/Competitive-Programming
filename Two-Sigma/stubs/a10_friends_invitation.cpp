// A10. Friends Invitation
//
// Given pairs of friends who dislike each other, return the maximum number of
// friends you can invite with no conflicts.
// Example: [(1,2),(2,3),(3,4)] -> 2.
//
// Rules the tests assume:
//   - People = distinct ids that appear in the pairs (ids can be any int).
//   - Return the largest number of people you can invite such that no
//     invited pair appears in conflicts. Empty input -> 0.
//   - Duplicate and reversed pairs may appear.
//   - At most 30 distinct people per call.
//
// Input:  T, then T test cases, each: m, then m lines "a b" (a conflicting pair).
// Output: one line per test case with the answer.
// Constraints: 0 <= m <= 500, at most 30 distinct ids per test case, ids fit in int.
#include <bits/stdc++.h>
using namespace std;

int maxInvite(const vector<pair<int, int>>& conflicts) {
    // your code here
    return 0;
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int m;
        cin >> m;
        vector<pair<int, int>> conflicts(m);
        for (auto& [a, b] : conflicts) {
            cin >> a >> b;
        }
        cout << maxInvite(conflicts) << "\n";
    }
}
#endif

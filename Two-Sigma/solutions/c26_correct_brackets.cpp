// Reference solution for C26 (Correct Brackets). Spoilers.
//
// Key ideas:
//   1. balance[i] = (#'(' - #')') in the first i characters. A sequence is valid iff
//      every balance >= 0 and the final balance is 0.
//   2. Inserting one bracket changes the final balance by +-1, so the original total must
//      be -1 (insert '(') or +1 (insert ')'). Anything else -> 0 ways.
//   3. Inserting at position p leaves balance[0..p] unchanged and shifts balance[p..n] by
//      +1 for '(' or -1 for ')'. So position p works iff
//        - balance[j] >= 0 for all j <= p           (prefix check, scan left to right)
//        - min(balance[p..n]) + shift >= 0          (suffix min array)
//
// Complexity: O(n) time, O(n) space.
#include <bits/stdc++.h>
using namespace std;

int countInsertions(const string& s) {
    int n = s.size();

    // balance[i] = balance after the first i characters
    vector<int> balance(n + 1, 0);
    for (int i = 0; i < n; i++) {
        balance[i + 1] = balance[i] + (s[i] == '(' ? 1 : -1);
    }

    int total = balance[n];
    if (total != 1 && total != -1) {
        return 0;
    }
    // total == -1: we must insert '(' (shift +1); total == +1: insert ')' (shift -1)
    int shift = (total == -1) ? 1 : -1;

    // minFrom[p] = min(balance[p], balance[p+1], ..., balance[n])
    vector<int> minFrom(n + 2, INT_MAX);
    for (int p = n; p >= 0; p--) {
        minFrom[p] = min(minFrom[p + 1], balance[p]);
    }

    int ways = 0;
    for (int p = 0; p <= n; p++) {
        // the prefix before the insertion is untouched, so it must already be >= 0;
        // once it dips below 0, no later position can work either
        if (balance[p] < 0) {
            break;
        }
        if (minFrom[p] + shift >= 0) {
            ways++;
        }
    }
    return ways;
}

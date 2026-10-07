// C26. Correct Brackets (insert one bracket)
//
// Count the ways to insert a single '(' or ')' at any position of string s so
// the result is a valid bracket sequence.
//
// Rules the tests assume:
//   - Count (position, char) pairs: position in 0..n, char in '(' / ')'.
//   - Pairs that produce the same resulting string still count separately.
//   - s contains only '(' and ')'. Empty s -> 0.
//   - n up to 1e6.
//
// Input:  T, then T test cases, each: n, then (if n > 0) the string s of length n.
// Output: one line per test case with the count.
// Constraints: 0 <= n <= 1e6, sum of n <= 2e6, s contains only '(' and ')'.
#include <bits/stdc++.h>
using namespace std;

int countInsertions(const string& s) {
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
        int n;
        cin >> n;
        string s;
        if (n > 0) {
            cin >> s;
        }
        cout << countInsertions(s) << "\n";
    }
}
#endif

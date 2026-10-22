// C20. Multiply Strings
//
// Multiply two arbitrarily large integers given as strings and return the
// product as a string. Do not use any big-number library.
//
// Rules:
//   - Inputs match -?[0-9]+ and may have leading zeros ("007", "-000").
//   - Output has no leading zeros and is never "-0".
//
// Input:  T, then T lines, each: a b
// Output: one line per test case with a * b.
// Constraints: each number has up to 5000 digits.
#include <bits/stdc++.h>
using namespace std;

string multiplyStrings(string a, string b) {
    // your code here
    return "";
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        cout << multiplyStrings(a, b) << "\n";
    }
}
#endif

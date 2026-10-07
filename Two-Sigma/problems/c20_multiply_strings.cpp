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
    if (a == "0" || b == "0") {
        return "0";
    }
    string answer = "";
    if ((a[0] == '-' || b[0] == '-') && !(a[0] == '-' && b[0] == '-')) {
        answer += '-';
    }

    vector<int> result(a.size() + b.size(), 0);
    for (int i = a.size() - 1; i >= 0; i--) {
        for (int j = b.size() - 1; j >= 0; j--) {
            int product = (a[i] - '0') * (b[j] - '0');
            int sum = product + result[i + j + 1];
            result[i + j + 1] = product % 10;
            result[i + j] += product / 10;
        }
    }

    int idx = 0;
    while (idx < result.size() && result[idx] == 0) {
        idx += 1;
    }
    while (idx < result.size()) {
        answer += to_string(result[idx]);
        idx++;
    }
    return answer;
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

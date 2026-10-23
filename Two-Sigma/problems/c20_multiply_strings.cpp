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
    if (a == "0" || b == "0") {
        return "0";
    }
    // either is negative but not both
    string answer = "";
    if (!(a[0] == '-' && b[0] == '-') && (a[0] == '-' || b[0] == '-')) {
        answer += '-';
    }
    if (a[0] == '-') {
        a = a.substr(1);
    }
    if (b[0] == '-') {
        b = b.substr(1);
    }

    // your code here
    int m = a.size(), n = b.size();
    vector<int> result(m + n, 0);
    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            int sum = result[i + j + 1] + (a[i] - '0') * (b[j] - '0');
            result[i + j + 1] = sum % 10;
            result[i + j] += sum / 10;
        }
    }

    int index = 0;
    while (index < result.size() && result[index] == 0) {
        index += 1;
    }
    if (index == result.size()) {
        return "0";
    }
    while (index < result.size()) {
        answer += to_string(result[index]);
        index += 1;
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

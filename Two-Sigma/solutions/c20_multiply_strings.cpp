// Reference solution for C20 (Multiply Strings). Spoilers.
//
// Key ideas:
//   1. Strip the signs first and remember whether the result is negative (signs differ).
//   2. Grade-school multiplication: digit a[i] times digit b[j] lands in position i + j + 1
//      of an (n + m)-digit result; the carry goes to position i + j.
//   3. Strip leading zeros. If nothing is left the answer is "0" (never "-0").
//
// Complexity: O(n * m) time, O(n + m) space.
#include <bits/stdc++.h>
using namespace std;

string multiplyStrings(string a, string b) {
    bool negative = false;
    if (a[0] == '-') {
        negative = !negative;
        a = a.substr(1);
    }
    if (b[0] == '-') {
        negative = !negative;
        b = b.substr(1);
    }

    int n = a.size(), m = b.size();
    vector<int> digits(n + m, 0);  // digits[0] is the most significant

    // walk from the least significant digits so carries move left
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            int sum = digits[i + j + 1] + (a[i] - '0') * (b[j] - '0');
            digits[i + j + 1] = sum % 10;
            digits[i + j] += sum / 10;  // may temporarily exceed 9; fixed when i + j is processed
        }
    }

    string result;
    for (int d : digits) {
        if (result.empty() && d == 0) continue;  // skip leading zeros
        result += char('0' + d);
    }
    if (result.empty()) {
        return "0";  // product is zero: no sign
    }
    return negative ? "-" + result : result;
}

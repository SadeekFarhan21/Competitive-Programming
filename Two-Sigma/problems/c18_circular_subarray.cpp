// C18. Circular Subarray (max sum)
//
// Given a non-empty circular array of integers, return the maximum sum of a
// non-empty contiguous subarray that may wrap around. Each element can be used
// at most once.
//
// Input:  T, then T test cases, each: n, then n integers.
// Output: one line per test case with the answer.
// Constraints: 1 <= n <= 3e5, sum of n <= 3e5, each value fits in long long.
#include <bits/stdc++.h>
using namespace std;

long long maxCircularSubarray(const vector<int>& nums) {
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
        vector<int> a(n);
        for (int& x : a) {
            cin >> x;
        }
        cout << maxCircularSubarray(a) << "\n";
    }
}
#endif

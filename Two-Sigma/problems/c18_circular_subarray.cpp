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
#define ll long long

long long maxCircularSubarray(const vector<int> &nums) {
    // your code here
    ll local_max = nums[0];
    ll local_min = nums[0];
    ll global_max = nums[0];
    ll global_min = nums[0];
    ll total = nums[0];
    for (ll i = 1; i < nums.size(); i++) {
        local_max = max<ll>(nums[i], nums[i] + local_max);
        local_min = min<ll>(nums[i], nums[i] + local_min);
        global_max = max(local_max, global_max);
        global_min = min(local_min, global_min);
        total += nums[i];
    }
    if (global_max < 0) {
        return global_max;
    }
    return max(total - global_min, global_max);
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
        for (int &x : a) {
            cin >> x;
        }
        cout << maxCircularSubarray(a) << "\n";
    }
}
#endif

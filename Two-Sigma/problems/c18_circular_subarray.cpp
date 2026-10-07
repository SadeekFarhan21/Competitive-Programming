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

long long maxCircularSubarray(const vector<long long> &nums) {
    long long curr_min = nums[0];
    long long curr_max = nums[0];
    long long minimum = nums[0];
    long long maximum = nums[0];
    long long total = nums[0];
    long long n = nums.size();
    for (size_t i = 1; i < n; i++) {
        curr_min = min(nums[i], nums[i] + curr_min);
        curr_max = max(nums[i], nums[i] + curr_max);
        maximum = max(maximum, curr_max);
        minimum = min(minimum, curr_min);
        total += nums[i];
    }
    if (maximum < 0) {
        return maximum;
    }
    return max(maximum, total - minimum);
}

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        vector<long long> a(n);
        for (long long &x : a) {
            cin >> x;
        }
        cout << maxCircularSubarray(a) << "\n";
    }
}
#endif

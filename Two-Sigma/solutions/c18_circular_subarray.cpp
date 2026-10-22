// Reference solution for C18 (Circular Subarray). Spoilers.
//
// Key ideas:
//   1. A best circular subarray either does NOT wrap (plain Kadane max) or it DOES wrap.
//   2. A wrapping subarray = whole array minus one contiguous middle piece. To make it as
//      big as possible, remove the most negative middle piece: total - (Kadane min).
//   3. If every number is negative, "total - min" would remove everything (empty subarray,
//      not allowed), so the answer is just the plain Kadane max (the largest element).
//
// Complexity: O(n) time, O(1) extra space.
#include <bits/stdc++.h>
using namespace std;

long long maxCircularSubarray(const vector<int>& nums) {
    long long total = 0;

    long long maxEndingHere = 0, bestMax = LLONG_MIN;  // Kadane for the largest sum
    long long minEndingHere = 0, bestMin = LLONG_MAX;  // Kadane for the smallest sum

    for (int x : nums) {
        total += x;

        // either extend the previous run or start fresh at x
        maxEndingHere = max(maxEndingHere + x, (long long)x);
        bestMax = max(bestMax, maxEndingHere);

        minEndingHere = min(minEndingHere + x, (long long)x);
        bestMin = min(bestMin, minEndingHere);
    }

    // all negative: the wrap case would be empty, so only the normal case is valid
    if (bestMax < 0) {
        return bestMax;
    }
    long long bestWrapping = total - bestMin;
    return max(bestMax, bestWrapping);
}

// Reference solution for A01 (Maximum Drawdown). Spoilers.
//
// Key ideas:
//   1. A drawdown is peak - trough with the peak BEFORE the trough.
//   2. Walk left to right keeping the highest price seen so far (the best possible peak
//      for any later day). Today's drop is peakSoFar - price; keep the largest.
//   3. Start the answer at 0: prices that never fall, n <= 1 and empty input all give 0.
//   (Same shape as "best time to buy and sell stock", with the sign flipped.)
//
// Complexity: O(n) time, O(1) space.
#include <bits/stdc++.h>
using namespace std;

long long maxDrawdown(const vector<int>& prices) {
    long long peakSoFar = LLONG_MIN;
    long long worstDrop = 0;
    for (int price : prices) {
        peakSoFar = max(peakSoFar, (long long)price);
        worstDrop = max(worstDrop, peakSoFar - price);
    }
    return worstDrop;
}

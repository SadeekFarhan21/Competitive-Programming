// Reference solution for B17 (Max Drawdown over every window). Spoilers.
//
// Key ideas:
//   1. A monotonic deque is NOT enough: the drawdown depends on the ORDER of prices in the
//      window, not just its max and min.
//   2. Summarise a run of prices (in time order) as (max, min, best drop). Two runs L then R
//      combine as: max = max(L.max, R.max), min = min(L.min, R.min),
//      best = max(L.best, R.best, L.max - R.min)   (peak in L, trough in R).
//      This combine is associative, so any "sliding window aggregate" trick works.
//   3. Sliding window = a queue built from two stacks. Each stack slot caches the combined
//      summary of itself and everything beneath it, so the whole window's summary is
//      combine(front stack's top, back stack's top). When the front stack is empty, pour
//      the back stack into it (each price moves once -> O(1) amortised).
//   Alternative: a segment tree over the prices with the same combine, O(n log n).
//
// Complexity: O(n) amortised time, O(k) space.
#include <bits/stdc++.h>
using namespace std;

struct Summary {
    long long max, min, best;
};

static Summary single(long long price) { return {price, price, 0}; }

// `earlier` must come before `later` in time.
static Summary combine(const Summary& earlier, const Summary& later) {
    return {std::max(earlier.max, later.max), std::min(earlier.min, later.min),
            std::max({earlier.best, later.best, earlier.max - later.min})};
}

// A FIFO queue of prices that can report the Summary of everything inside it.
struct WindowQueue {
    // back: newest on top. Slot i = summary of back[0..i] (older ones below, so "below, then me").
    vector<long long> backPrices;
    vector<Summary> backAgg;
    // front: oldest on top. Slot i = summary of front[i..0] (me, then the newer ones below).
    vector<Summary> frontAgg;

    void push(long long price) {
        Summary s = single(price);
        backAgg.push_back(backAgg.empty() ? s : combine(backAgg.back(), s));
        backPrices.push_back(price);
    }

    void pop() {
        if (frontAgg.empty()) {
            // pour back into front: the newest goes in first, so the oldest ends on top
            while (!backPrices.empty()) {
                Summary s = single(backPrices.back());
                backPrices.pop_back();
                frontAgg.push_back(frontAgg.empty() ? s : combine(s, frontAgg.back()));
            }
            backAgg.clear();
        }
        frontAgg.pop_back();
    }

    Summary summary() const {
        if (frontAgg.empty()) return backAgg.back();
        if (backAgg.empty()) return frontAgg.back();
        return combine(frontAgg.back(), backAgg.back());  // front holds the older prices
    }
};

vector<long long> windowDrawdown(const vector<int>& prices, int k) {
    WindowQueue window;
    vector<long long> answers;
    for (size_t i = 0; i < prices.size(); i++) {
        window.push(prices[i]);
        if ((int)i >= k) window.pop();                           // drop prices[i - k]
        if ((int)i >= k - 1) answers.push_back(window.summary().best);  // window is full
    }
    return answers;
}

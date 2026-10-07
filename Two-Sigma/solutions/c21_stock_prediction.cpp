// Reference solution for C21 (Stock Prediction). Spoilers.
//
// Key ideas:
//   1. For every day, precompute the nearest day to the LEFT with a strictly smaller
//      price, and the nearest one to the RIGHT. A monotonic stack does each in O(n).
//   2. Stack rule: walking in one direction, pop while the top's price >= current price
//      (those can never be "strictly smaller" for anyone further on); what's left on top
//      is the answer for the current day.
//   3. A query picks the nearer of the two; on a tie the LEFT one (smaller day number).
//      Days are 1-indexed; out-of-range day or no smaller day -> -1.
//
// Complexity: O(n + q) time, O(n) space.
#include <bits/stdc++.h>
using namespace std;

// For each index, the nearest index in the given direction with a strictly smaller
// price, or -1 if none.
static vector<int> nearestSmaller(const vector<int>& prices, bool lookLeft) {
    int n = prices.size();
    vector<int> result(n, -1);
    vector<int> stack;  // indices; prices strictly increase from bottom to top
    for (int step = 0; step < n; step++) {
        int i = lookLeft ? step : n - 1 - step;
        while (!stack.empty() && prices[stack.back()] >= prices[i]) {
            stack.pop_back();
        }
        if (!stack.empty()) result[i] = stack.back();
        stack.push_back(i);
    }
    return result;
}

vector<int> predictAnswers(const vector<int>& prices, const vector<int>& queries) {
    int n = prices.size();
    vector<int> left = nearestSmaller(prices, true);
    vector<int> right = nearestSmaller(prices, false);

    vector<int> answers;
    for (int day : queries) {
        int i = day - 1;  // 1-indexed day -> 0-indexed position
        if (i < 0 || i >= n) {
            answers.push_back(-1);
            continue;
        }
        int l = left[i], r = right[i];
        int best;
        if (l == -1 && r == -1) best = -1;
        else if (l == -1) best = r;
        else if (r == -1) best = l;
        else best = (i - l <= r - i) ? l : r;  // tie -> left (the smaller day)
        answers.push_back(best == -1 ? -1 : best + 1);
    }
    return answers;
}

int predictAnswer(const vector<int>& prices, int day) {
    return predictAnswers(prices, {day})[0];
}

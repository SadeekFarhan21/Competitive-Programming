// Reference solution for C29 (Linear Interpolator). Spoilers.
//
// Key ideas:
//   1. Queries are not sorted, so find each query's segment with a binary search:
//      the last known x that is <= the query.
//   2. Clamp that index to n - 2 so a query equal to the last x still has a right
//      neighbour. An exact match on any known x returns its y directly (no rounding).
//   3. (x - x1) * (y2 - y1) can reach 2^64: it overflows int AND long long, so do the
//      arithmetic in double (or __int128 for the numerator).
//
// Complexity: O((n + q) log n) time, O(q) extra space for the answers.
#include <bits/stdc++.h>
using namespace std;

// index i of the segment [xs[i], xs[i + 1]] that contains x (requires xs[0] <= x <= xs[n-1])
int findSegment(const vector<int>& xs, int x) {
    int lo = 0, hi = (int)xs.size() - 2;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (xs[mid] <= x) {
            lo = mid;  // xs[mid] is still at or left of x
        } else {
            hi = mid - 1;
        }
    }
    return lo;
}

double interpolateOnSegment(int x1, int y1, int x2, int y2, int x) {
    if (x == x1) {
        return y1;
    }
    if (x == x2) {
        return y2;
    }
    double dx = (double)x - x1;     // up to 2^32, exact in a double
    double rise = (double)y2 - y1;  // up to 2^32, exact in a double
    double run = (double)x2 - x1;
    return y1 + dx * rise / run;
}

vector<double> interpolate(const vector<int>& xs, const vector<int>& ys, const vector<int>& queries) {
    vector<double> result;
    result.reserve(queries.size());
    for (int x : queries) {
        int i = findSegment(xs, x);
        result.push_back(interpolateOnSegment(xs[i], ys[i], xs[i + 1], ys[i + 1], x));
    }
    return result;
}

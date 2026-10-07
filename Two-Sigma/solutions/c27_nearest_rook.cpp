// Reference solution for C27 (Nearest Rook). Spoilers.
//
// Key ideas:
//   1. A rook only "sees" points on the same vertical line (same x) or horizontal line
//      (same y). Group points by line, and sort each line by (position, name).
//   2. For a query point at position c on a line, only three kinds of points can win:
//        - another point at the same position c (distance 0),
//        - the nearest position below c,
//        - the nearest position above c.
//      Binary search finds them. Because each line is sorted by (position, name), the
//      first entry at any position is the smallest name there, which is the tie-break.
//   3. Do this on both lines, keep the best (distance, name). No candidate -> "NONE".
//
// Complexity: O(n log n) to build, O(log n) per query. O(n) space.
#include <bits/stdc++.h>
using namespace std;

namespace {

struct Entry {
    int pos;       // coordinate along the line
    string name;
    int index;     // which point this is

    bool operator<(const Entry& o) const {
        if (pos != o.pos) return pos < o.pos;
        return name < o.name;
    }
};

using Line = vector<Entry>;

bool positionBelow(const Entry& e, int value) { return e.pos < value; }
bool valueBelowPosition(int value, const Entry& e) { return value < e.pos; }

// first entry with position >= p
Line::const_iterator firstAtOrAfter(const Line& line, int p) {
    return lower_bound(line.begin(), line.end(), p, positionBelow);
}

// first entry with position > p
Line::const_iterator firstAfter(const Line& line, int p) {
    return upper_bound(line.begin(), line.end(), p, valueBelowPosition);
}

// Best answer so far: smallest distance, then smallest name.
struct Best {
    long long dist = LLONG_MAX;
    string name = "NONE";

    void consider(long long d, const string& candidate) {
        if (d < dist || (d == dist && candidate < name)) {
            dist = d;
            name = candidate;
        }
    }
};

// Check the candidates on one line for the query point `self` sitting at position c.
void searchLine(const Line& line, int c, int self, Best& best) {
    auto sameStart = firstAtOrAfter(line, c);  // run of entries at position c
    auto sameEnd = firstAfter(line, c);

    // same position: the run is sorted by name and contains `self` once,
    // so the answer is the first entry of the run that isn't self
    for (auto it = sameStart; it != sameEnd; ++it) {
        if (it->index != self) {
            best.consider(0, it->name);
            break;
        }
    }

    // nearest position below c: jump to the START of that run for the smallest name
    if (sameStart != line.begin()) {
        int below = prev(sameStart)->pos;
        best.consider((long long)c - below, firstAtOrAfter(line, below)->name);
    }

    // nearest position above c: sameEnd is already the first (smallest name) there
    if (sameEnd != line.end()) {
        best.consider((long long)sameEnd->pos - c, sameEnd->name);
    }
}

}  // namespace

vector<string> nearestRook(const vector<int>& x, const vector<int>& y,
                           const vector<string>& names, const vector<string>& queries) {
    int n = x.size();

    // vertical lines keyed by x (position = y), horizontal lines keyed by y (position = x)
    map<int, Line> byX, byY;
    unordered_map<string, int> indexOf;
    for (int i = 0; i < n; i++) {
        byX[x[i]].push_back({y[i], names[i], i});
        byY[y[i]].push_back({x[i], names[i], i});
        indexOf[names[i]] = i;
    }
    for (auto& [key, line] : byX) sort(line.begin(), line.end());
    for (auto& [key, line] : byY) sort(line.begin(), line.end());

    vector<string> answers;
    for (const string& q : queries) {
        auto found = indexOf.find(q);
        if (found == indexOf.end()) {
            answers.push_back("NONE");
            continue;
        }
        int self = found->second;

        Best best;
        searchLine(byX.at(x[self]), y[self], self, best);
        searchLine(byY.at(y[self]), x[self], self, best);
        answers.push_back(best.name);
    }
    return answers;
}

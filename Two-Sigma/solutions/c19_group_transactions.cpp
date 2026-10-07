// Reference solution for C19 (Group Transactions). Spoilers.
//
// Key ideas:
//   1. Count each item with a hash map.
//   2. Sort the (item, count) pairs: count descending, then name ascending.
//   3. Format as "name count".
//
// Complexity: O(n + k log k) time for n transactions and k distinct items, O(k) space.
#include <bits/stdc++.h>
using namespace std;

// more transactions first; on a tie, alphabetical
bool byCountThenName(const pair<string, int>& a, const pair<string, int>& b) {
    if (a.second != b.second) {
        return a.second > b.second;
    }
    return a.first < b.first;
}

vector<string> groupTransactions(const vector<string>& transactions) {
    unordered_map<string, int> count;
    for (const string& item : transactions) {
        count[item]++;
    }

    vector<pair<string, int>> items(count.begin(), count.end());
    sort(items.begin(), items.end(), byCountThenName);

    vector<string> result;
    for (const auto& [name, c] : items) {
        result.push_back(name + " " + to_string(c));
    }
    return result;
}

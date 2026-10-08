// C19. Group Transactions
//
// Group transactions by item name. Return strings "item count", sorted by count
// descending, then item name ascending.
// Example: ['notebook','notebook','mouse','keyboard','mouse']
//       -> ['mouse 2','notebook 2','keyboard 1'].
//
// Rules the tests assume:
//   - Format is "name count" with a single space. Empty input -> {}.
//   - Name comparison is plain std::string ordering (case-sensitive, 'B' < 'a').
//
// Input:  T, then T test cases, each: n, then n item names (no whitespace in names).
// Output: for each test case, the number of result lines k, then the k strings,
//         one per line.
// Constraints: 0 <= n <= 3e5, sum of n <= 3e5, at most 5e4 distinct names,
//              names are 1..20 printable characters.
#include <bits/stdc++.h>
using namespace std;

vector<string> groupTransactions(const vector<string> &transactions) {
    // your code here
    map<string, int> group;
    for (string item : transactions) {
        group[item] += 1;
    }
    vector<pair<int, string>> answer;
    for (auto x : group) {
        answer.push_back({x.second, x.first});
    }
    sort(answer.begin(), answer.end(), [](const pair<int, string> &a, const pair<int, string> &b) {
        if (a.first == b.first) {
            return a.second < b.second;
        }
        return a.first > b.first;
    });
    vector<string> formatted_answer;
    for (auto &[count, item] : answer) {
        formatted_answer.push_back(item + " " + to_string(count));
    }
    return formatted_answer;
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
        vector<string> tx(n);
        for (auto &s : tx) {
            cin >> s;
        }
        vector<string> res = groupTransactions(tx);
        cout << res.size() << "\n";
        for (const auto &s : res) {
            cout << s << "\n";
        }
    }
}
#endif

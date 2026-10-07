// C25. Top Events (top-K stream)
//
// Consume a stream of (EventKey, EventCount) pairs and return the top-K keys on
// demand. K is fixed up front.
//
// Rules:
//   - consume(key, count): `count` is the key's NEW ABSOLUTE count (not an increment).
//     For a given key, counts never decrease (the same count may be repeated).
//   - getTopK(): the min(K, #distinct keys) keys ordered by count descending, ties
//     broken by key ascending (std::string comparison).
//
// Constraints: 1 < K <= 100; up to 1.2e5 consume calls interleaved with up to 2e4
// getTopK calls; up to 1e5 distinct keys; counts up to 1e18.
//
// Input: first line is K; then one command per line until end of input:
//   CONSUME <key> <count>
//   TOP                 -> prints getTopK() space-separated, or EMPTY
// Output: one line per TOP command.
#include <bits/stdc++.h>
using namespace std;

class TopKEvents {
public:
    explicit TopKEvents(int k) {
        // your code here
    }

    void consume(const string& key, long long count) {
        // your code here
    }

    vector<string> getTopK() const {
        // your code here
        return {};
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    TopKEvents events(k);
    string cmd;
    while (cin >> cmd) {
        if (cmd == "CONSUME") {
            string key;
            long long count;
            cin >> key >> count;
            events.consume(key, count);
        } else if (cmd == "TOP") {
            vector<string> top = events.getTopK();
            if (top.empty()) {
                cout << "EMPTY\n";
            } else {
                for (int i = 0; i < (int)top.size(); i++) {
                    if (i > 0) {
                        cout << " ";
                    }
                    cout << top[i];
                }
                cout << "\n";
            }
        }
    }
}
#endif

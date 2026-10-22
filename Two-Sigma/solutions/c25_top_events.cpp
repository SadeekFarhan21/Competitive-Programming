// Reference solution for C25. Spoilers.
//
// Key ideas:
//   1. `count` is the key's new ABSOLUTE count, so consume() replaces, never adds.
//   2. Keep two structures in sync:
//        counts : key -> current count            (to find a key's old entry)
//        ranked : ordered set of (-count, key)    (best first)
//      Storing -count makes the set's natural order "count desc, then key asc",
//      which is exactly the required tie-break.
//   3. Update = erase the old (-oldCount, key) pair, insert the new one.
//      A set works as a priority queue that supports updates.
//   4. getTopK walks the first K entries of the set.
//
// Cost: consume O(log n); getTopK O(K); memory O(distinct keys).
#include <bits/stdc++.h>
using namespace std;

class TopKEvents {
public:
    explicit TopKEvents(int k) : K(k) {}

    void consume(const string& key, long long count) {
        auto existing = counts.find(key);
        if (existing != counts.end()) {
            ranked.erase({-existing->second, key});  // idea 3: remove the stale entry first
            existing->second = count;
        } else {
            counts[key] = count;
        }
        ranked.insert({-count, key});
    }

    vector<string> getTopK() const {
        vector<string> top;
        for (const auto& [negCount, key] : ranked) {
            if ((int)top.size() == K) {
                break;
            }
            top.push_back(key);
        }
        return top;
    }

private:
    int K;
    unordered_map<string, long long> counts;  // key -> current count
    set<pair<long long, string>> ranked;      // (-count, key): highest count first, then key asc
};

// C22. Multi-Level Cache Simulator
//
// Build a two-level cache (L1, L2) in front of a backing store. Both levels use
// least-recently-used (LRU) eviction. A miss in L1 checks L2; an L2 hit promotes
// the item to L1; an L1 eviction writes back to L2; an L2 eviction writes back to
// the backing store.
//
// Rules:
//   - L1 and L2 are exclusive: a key lives in at most one of them.
//   - get(key):
//       L1 hit  -> key becomes most recently used in L1, return value.
//       L2 hit  -> remove from L2, insert into L1 as most recent (with evictions), return value.
//       miss    -> if key is in the store: insert into L1 (with evictions), return value.
//                  otherwise return -1 and cache nothing.
//   - put(key, value): writes into L1 as most recent (removing the key from L2 if
//     it is there), then handles evictions.
//   - Evictions: if L1 is over capacity, its least recently used entry moves to L2
//     as most recent; if L2 is then over capacity, its least recently used entry is
//     written to the store.
//   - The store changes ONLY on an L2 eviction or flush().
//   - flush(): writes every L1 and L2 entry to the store; both levels keep their contents.
//
// Constraints: capacities >= 1, values >= 0, up to 2e5 operations with capacities
// in the thousands.
//
// Input:  l1 l2 s, then s lines "key value" (initial store), then Q, then Q commands:
//           GET k | PUT k v | FLUSH | STORE
// Output: per GET: the returned value. Per STORE: the backing store's contents
//         sorted by key as "k:v k:v ...", or "EMPTY".
#include <bits/stdc++.h>
using namespace std;

class TwoLevelCache {
public:
    TwoLevelCache(int l1Capacity, int l2Capacity, unordered_map<int, int>& backing) {
        // your code here
    }

    int get(int key) {
        // your code here
        return -1;
    }

    void put(int key, int value) {
        // your code here
    }

    void flush() {
        // your code here
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l1, l2, s;
    cin >> l1 >> l2 >> s;
    unordered_map<int, int> store;
    for (int i = 0; i < s; i++) {
        int k, v;
        cin >> k >> v;
        store[k] = v;
    }
    TwoLevelCache cache(l1, l2, store);
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "GET") {
            int k;
            cin >> k;
            cout << cache.get(k) << "\n";
        } else if (cmd == "PUT") {
            int k, v;
            cin >> k >> v;
            cache.put(k, v);
        } else if (cmd == "FLUSH") {
            cache.flush();
        } else if (cmd == "STORE") {
            map<int, int> sorted(store.begin(), store.end());
            if (sorted.empty()) {
                cout << "EMPTY";
            }
            bool first = true;
            for (const auto& [k, v] : sorted) {
                if (!first) {
                    cout << " ";
                }
                cout << k << ":" << v;
                first = false;
            }
            cout << "\n";
        }
    }
}
#endif

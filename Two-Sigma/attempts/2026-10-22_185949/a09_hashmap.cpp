// A09. HashMap from Scratch (separate chaining + resizing)
//
// Implement a hash map from long long keys to long long values WITHOUT using any
// standard hash table or tree container (no unordered_map, unordered_set, map, set).
// Use an array of buckets, each a linked list (chaining) of (key, value) nodes.
//
// Rules the tests assume:
//   - Start with 16 buckets. After a put() that ADDS a new key, if size > 0.75 * buckets,
//     double the bucket count and rehash every entry into the new array. Updating an
//     existing key never resizes. remove() never shrinks.
//   - put(k, v): insert, or overwrite the value if k is already present.
//   - get(k): the value, or nullopt if absent.
//   - remove(k): true if k was present (and is now gone), else false.
//   - size(): number of keys. bucketCount(): current number of buckets.
//   - HashMap(true) must send every key to bucket 0 (a deliberately bad hash) so that
//     collisions are tested; everything else must still work. HashMap() uses a real hash.
//   - Keys can be negative.
//
// Input:  Q, then Q commands, one per line:
//           NEW / NEWBAD    replace the map with a fresh HashMap() / HashMap(true)
//           PUT k v         (no output)
//           GET k           -> value, or NONE
//           DEL k           -> 1 if removed, else 0
//           SIZE            -> size()
//           CAP             -> bucketCount()
// Output: one line per GET / DEL / SIZE / CAP.
// Constraints: Q <= 3e5; |k|, |v| <= 1e18; with NEWBAD at most 2000 keys are live.
#include <bits/stdc++.h>
using namespace std;

class HashMap {
public:
    explicit HashMap(bool badHash = false) {
        // your code here
    }

    void put(long long key, long long value) {
        // your code here
    }

    optional<long long> get(long long key) const {
        // your code here
        return nullopt;
    }

    bool remove(long long key) {
        // your code here
        return false;
    }

    size_t size() const {
        // your code here
        return 0;
    }

    size_t bucketCount() const {
        // your code here
        return 0;
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    auto m = make_unique<HashMap>();
    while (q--) {
        string op;
        cin >> op;
        if (op == "NEW") {
            m = make_unique<HashMap>();
        } else if (op == "NEWBAD") {
            m = make_unique<HashMap>(true);
        } else if (op == "PUT") {
            long long k, v;
            cin >> k >> v;
            m->put(k, v);
        } else if (op == "GET") {
            long long k;
            cin >> k;
            auto v = m->get(k);
            if (v) {
                cout << *v << "\n";
            } else {
                cout << "NONE\n";
            }
        } else if (op == "DEL") {
            long long k;
            cin >> k;
            cout << (m->remove(k) ? 1 : 0) << "\n";
        } else if (op == "SIZE") {
            cout << m->size() << "\n";
        } else if (op == "CAP") {
            cout << m->bucketCount() << "\n";
        }
    }
}
#endif

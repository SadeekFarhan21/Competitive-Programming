// Reference solution for C22. Spoilers.
//
// Key ideas:
//   1. Write ONE LRU class first: a list of (key, value) with the most recent at the front,
//      plus a hash map key -> list iterator. splice() moves a node to the front in O(1).
//      put() returns the evicted (key, value) if it went over capacity.
//   2. Every insert into L1 goes through insertL1(), which runs the eviction chain:
//      L1 eviction -> put into L2 -> L2 eviction -> write to the store.
//   3. L1 and L2 are exclusive: when a key moves up to L1 (L2 hit, or put), erase it from L2.
//   4. The store only changes on an L2 eviction or flush(). A miss that is not in the
//      store returns -1 and caches nothing.
//
// Cost: O(1) average per get/put; flush is O(L1 + L2).
#include <bits/stdc++.h>
using namespace std;

class LRU {
public:
    explicit LRU(int cap) : capacity(cap) {}

    // If present: copy the value out, mark as most recent, return true.
    bool get(int key, int& value) {
        auto it = pos.find(key);
        if (it == pos.end()) {
            return false;
        }
        items.splice(items.begin(), items, it->second);  // move node to the front
        value = it->second->second;
        return true;
    }

    // Insert or update as most recent. Returns the evicted entry, if any.
    optional<pair<int, int>> put(int key, int value) {
        auto it = pos.find(key);
        if (it != pos.end()) {
            it->second->second = value;
            items.splice(items.begin(), items, it->second);
            return nullopt;
        }
        items.push_front({key, value});
        pos[key] = items.begin();
        if ((int)items.size() > capacity) {
            pair<int, int> victim = items.back();  // least recently used
            pos.erase(victim.first);
            items.pop_back();
            return victim;
        }
        return nullopt;
    }

    void erase(int key) {
        auto it = pos.find(key);
        if (it != pos.end()) {
            items.erase(it->second);
            pos.erase(it);
        }
    }

    const list<pair<int, int>>& all() const { return items; }

private:
    int capacity;
    list<pair<int, int>> items;                                  // front = most recent
    unordered_map<int, list<pair<int, int>>::iterator> pos;      // key -> node in items
};

class TwoLevelCache {
public:
    TwoLevelCache(int l1Capacity, int l2Capacity, unordered_map<int, int>& backing)
        : l1(l1Capacity), l2(l2Capacity), store(backing) {}

    int get(int key) {
        int value;
        if (l1.get(key, value)) {  // L1 hit: get() already made it most recent
            return value;
        }
        if (l2.get(key, value)) {  // L2 hit: promote to L1 (levels are exclusive)
            l2.erase(key);
            insertL1(key, value);
            return value;
        }
        auto it = store.find(key);
        if (it == store.end()) {   // nowhere: cache nothing
            return -1;
        }
        insertL1(key, it->second);  // store hit: bring into L1 (store itself unchanged)
        return it->second;
    }

    void put(int key, int value) {
        l2.erase(key);  // the key must not stay in L2 with an old value
        insertL1(key, value);
    }

    void flush() {
        for (const auto& [k, v] : l1.all()) store[k] = v;
        for (const auto& [k, v] : l2.all()) store[k] = v;
    }

private:
    LRU l1;
    LRU l2;
    unordered_map<int, int>& store;

    // Insert into L1 and run the eviction chain L1 -> L2 -> store.
    void insertL1(int key, int value) {
        auto fromL1 = l1.put(key, value);
        if (!fromL1) {
            return;
        }
        auto fromL2 = l2.put(fromL1->first, fromL1->second);
        if (fromL2) {
            store[fromL2->first] = fromL2->second;
        }
    }
};

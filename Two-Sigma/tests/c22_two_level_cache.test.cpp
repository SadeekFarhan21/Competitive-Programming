#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c22_two_level_cache.cpp"
#undef int  // in case the solution uses #define int long long

// Independent model: plain vectors, front = most recent.
struct Model {
    int c1, c2;
    vector<pair<int, int>> L1, L2;
    unordered_map<int, int> store;
    static int find(const vector<pair<int, int>>& v, int k) {
        for (int i = 0; i < (int)v.size(); i++) if (v[i].first == k) return i;
        return -1;
    }
    void insertL1(int k, int v) {
        L1.insert(L1.begin(), {k, v});
        if ((int)L1.size() > c1) {
            auto e = L1.back();
            L1.pop_back();
            L2.insert(L2.begin(), e);
            if ((int)L2.size() > c2) {
                auto e2 = L2.back();
                L2.pop_back();
                store[e2.first] = e2.second;
            }
        }
    }
    int get(int k) {
        int i = find(L1, k);
        if (i >= 0) {
            auto e = L1[i];
            L1.erase(L1.begin() + i);
            L1.insert(L1.begin(), e);
            return e.second;
        }
        i = find(L2, k);
        if (i >= 0) {
            auto e = L2[i];
            L2.erase(L2.begin() + i);
            insertL1(e.first, e.second);
            return e.second;
        }
        if (store.count(k)) {
            insertL1(k, store[k]);
            return store[k];
        }
        return -1;
    }
    void put(int k, int v) {
        int i = find(L1, k);
        if (i >= 0) {
            L1.erase(L1.begin() + i);
            L1.insert(L1.begin(), {k, v});
            return;
        }
        i = find(L2, k);
        if (i >= 0) L2.erase(L2.begin() + i);
        insertL1(k, v);
    }
    void flush() {
        for (const auto& [k, v] : L1) store[k] = v;
        for (const auto& [k, v] : L2) store[k] = v;
    }
};

static map<int, int> sorted(const unordered_map<int, int>& m) { return map<int, int>(m.begin(), m.end()); }

int main() {
    CASE("walkthrough L1=2, L2=2");
    unordered_map<int, int> store = {{1, 100}, {2, 200}, {3, 300}};
    const map<int, int> initial = sorted(store);
    TwoLevelCache c(2, 2, store);

    c.put(10, 1);
    c.put(11, 2);
    c.put(12, 3);   // L1=[12,11]  L2=[10]
    c.put(13, 4);   // L1=[13,12]  L2=[11,10]
    CHECK_EQ(sorted(store), initial);  // write-back: nothing reaches the store yet
    c.put(14, 5);   // L1=[14,13]  L2=[12,11]  10 -> store
    CHECK_EQ(sorted(store), (map<int, int>{{1, 100}, {2, 200}, {3, 300}, {10, 1}}));

    CASE("L2 hit promotes to L1 and pushes L1's LRU down");
    CHECK_EQ(c.get(11), 2);   // L1=[11,14]  L2=[13,12]
    CHECK_EQ(sorted(store), (map<int, int>{{1, 100}, {2, 200}, {3, 300}, {10, 1}}));

    CASE("miss loads from store into L1 and cascades");
    CHECK_EQ(c.get(1), 100);  // L1=[1,11]  L2=[14,13]  12 -> store
    CHECK_EQ(sorted(store), (map<int, int>{{1, 100}, {2, 200}, {3, 300}, {10, 1}, {12, 3}}));

    CASE("absent key returns -1 and changes nothing");
    CHECK_EQ(c.get(99), -1);
    CHECK_EQ(c.get(-5), -1);
    CHECK_EQ(sorted(store), (map<int, int>{{1, 100}, {2, 200}, {3, 300}, {10, 1}, {12, 3}}));

    CASE("put on a key in L2 moves it to L1 with the new value");
    c.put(13, 40);            // L1=[13,1]  L2=[11,14]
    CHECK_EQ(c.get(14), 5);   // L1=[14,13] L2=[1,11]
    CHECK_EQ(c.get(13), 40);  // L1 hit
    CHECK_EQ(c.get(12), 3);   // from store: L1=[12,13] L2=[14,1], 11 -> store
    CHECK_EQ(store[11], 2);
    CHECK_EQ(store.count(13), (size_t)0);  // dirty value still only in cache

    CASE("flush writes everything, caches keep contents");
    c.flush();
    CHECK_EQ(sorted(store), (map<int, int>{{1, 100}, {2, 200}, {3, 300}, {10, 1}, {11, 2}, {12, 3}, {13, 40}, {14, 5}}));
    CHECK_EQ(c.get(13), 40);

    CASE("cached value wins over stale store value");
    c.put(2, 999);
    CHECK_EQ(c.get(2), 999);
    CHECK_EQ(store[2], 200);

    CASE("capacities 1 and 1");
    {
        unordered_map<int, int> s;
        TwoLevelCache t(1, 1, s);
        t.put(1, 1);
        t.put(2, 2);   // L1=[2] L2=[1]
        CHECK(s.empty());
        t.put(3, 3);   // L1=[3] L2=[2], 1 -> store
        CHECK_EQ(sorted(s), (map<int, int>{{1, 1}}));
        CHECK_EQ(t.get(2), 2);  // L1=[2] L2=[3]
        CHECK_EQ(t.get(1), 1);  // from store: L1=[1] L2=[2], 3 -> store
        CHECK_EQ(sorted(s), (map<int, int>{{1, 1}, {3, 3}}));
        t.put(1, 50);  // L1 hit update, no cascade
        CHECK_EQ(sorted(s), (map<int, int>{{1, 1}, {3, 3}}));
        t.flush();
        CHECK_EQ(sorted(s), (map<int, int>{{1, 50}, {2, 2}, {3, 3}}));
    }

    CASE("L1 get refreshes recency");
    {
        unordered_map<int, int> s;
        TwoLevelCache t(2, 5, s);
        t.put(1, 1);
        t.put(2, 2);
        CHECK_EQ(t.get(1), 1);  // L1=[1,2]
        t.put(3, 3);            // evicts 2 (LRU), not 1
        CHECK_EQ(t.get(1), 1);
        t.flush();
        CHECK_EQ(sorted(s), (map<int, int>{{1, 1}, {2, 2}, {3, 3}}));
    }

    CASE("random ops vs model (store compared after every op)");
    mt19937 rng(31337);
    bool bad = false;
    for (int it = 0; it < 300 && !bad; it++) {
        int c1 = rng() % 4 + 1, c2 = rng() % 4 + 1, keys = rng() % 12 + 2;
        unordered_map<int, int> s;
        for (int k = 0; k < keys; k++) if (rng() % 2) s[k] = rng() % 1000;
        Model m{c1, c2, {}, {}, s};
        TwoLevelCache t(c1, c2, s);
        for (int op = 0; op < 60 && !bad; op++) {
            int r = rng() % 10, k = rng() % keys;
            string desc;
            if (r < 5) {
                desc = "get(" + to_string(k) + ")";
                int got = t.get(k), exp = m.get(k);
                if (got != exp) {
                    CHECK_EQ(got, exp);
                    bad = true;
                }
            } else if (r < 9) {
                int v = rng() % 1000;
                desc = "put(" + to_string(k) + "," + to_string(v) + ")";
                t.put(k, v);
                m.put(k, v);
            } else {
                desc = "flush()";
                t.flush();
                m.flush();
            }
            if (!bad && s != m.store) {
                CHECK_EQ(sorted(s), sorted(m.store));
                bad = true;
            }
            if (bad) {
                cout << "      after " << desc << " (L1=" << c1 << ", L2=" << c2 << ", random case " << it << ", op " << op << ")\n";
            } else {
                CHECK(true);
            }
        }
    }

    TIMED("2e5 ops, L1=1000 L2=5000", 2000) {
        unordered_map<int, int> s;
        for (int k = 0; k < 20000; k++) s[k] = k;
        TwoLevelCache t(1000, 5000, s);
        long long sum = 0;
        for (int i = 0; i < 200000; i++) {
            int k = rng() % 20000;
            if (i % 3 == 0) t.put(k, i);
            else sum += t.get(k);
        }
        CHECK(sum > 0);
    }

    return th::summary();
}

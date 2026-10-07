#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a09_hashmap.cpp"
#undef int  // in case the solution uses #define int long long

using O = optional<long long>;

static size_t expectedCap(size_t maxSize) {
    size_t cap = 16, n = 0;
    while (n < maxSize) {
        n++;
        if (n * 4 > cap * 3) cap *= 2;
    }
    return cap;
}

int main() {
    CASE("basic put / get");
    {
        HashMap m;
        CHECK_EQ(m.size(), (size_t)0);
        CHECK_EQ(m.bucketCount(), (size_t)16);
        CHECK(!m.get(1).has_value());
        m.put(1, 10);
        m.put(2, 20);
        CHECK_EQ(m.get(1), O(10));
        CHECK_EQ(m.get(2), O(20));
        CHECK(!m.get(3).has_value());
        CHECK_EQ(m.size(), (size_t)2);
    }

    CASE("update existing key");
    {
        HashMap m;
        m.put(5, 1);
        m.put(5, 2);
        CHECK_EQ(m.get(5), O(2));
        CHECK_EQ(m.size(), (size_t)1);
    }

    CASE("remove");
    {
        HashMap m;
        m.put(7, 70);
        CHECK(m.remove(7));
        CHECK(!m.remove(7));
        CHECK(!m.get(7).has_value());
        CHECK_EQ(m.size(), (size_t)0);
        m.put(7, 71);
        CHECK_EQ(m.get(7), O(71));
    }

    CASE("negative, zero and extreme keys");
    {
        HashMap m;
        m.put(-1, 1);
        m.put(0, 2);
        m.put(LLONG_MIN, 3);
        m.put(LLONG_MAX, 4);
        CHECK_EQ(m.get(-1), O(1));
        CHECK_EQ(m.get(0), O(2));
        CHECK_EQ(m.get(LLONG_MIN), O(3));
        CHECK_EQ(m.get(LLONG_MAX), O(4));
    }

    CASE("resize at 0.75 load: 12 keys stay at 16, the 13th doubles");
    {
        HashMap m;
        for (int i = 0; i < 12; i++) m.put(i, i);
        CHECK_EQ(m.bucketCount(), (size_t)16);
        m.put(12, 12);
        CHECK_EQ(m.bucketCount(), (size_t)32);
        m.put(12, 99);  // update: no resize
        CHECK_EQ(m.bucketCount(), (size_t)32);
        for (int i = 0; i < 12; i++) CHECK_EQ(m.get(i), O(i));  // rehashed, not copied
        CHECK_EQ(m.get(12), O(99));
    }

    CASE("remove never shrinks");
    {
        HashMap m;
        for (int i = 0; i < 100; i++) m.put(i * 1000003LL, i);
        size_t cap = m.bucketCount();
        for (int i = 0; i < 100; i++) CHECK(m.remove(i * 1000003LL));
        CHECK_EQ(m.bucketCount(), cap);
        CHECK_EQ(m.size(), (size_t)0);
    }

    CASE("bad hash: everything collides, still correct");
    {
        HashMap m(true);
        for (int i = 0; i < 200; i++) m.put(i * 7 - 300, i);
        CHECK_EQ(m.size(), (size_t)200);
        CHECK_EQ(m.bucketCount(), expectedCap(200));
        for (int i = 0; i < 200; i += 2) CHECK(m.remove(i * 7 - 300));
        for (int i = 0; i < 200; i++) {
            if (i % 2) CHECK_EQ(m.get(i * 7 - 300), O(i));
            else CHECK(!m.get(i * 7 - 300).has_value());
        }
        CHECK(!m.remove(123456));
        // removing the middle, head and tail of one long chain
        HashMap c(true);
        for (int i = 0; i < 5; i++) c.put(i, i);
        CHECK(c.remove(2));
        CHECK(c.remove(0));
        CHECK(c.remove(4));
        CHECK_EQ(c.get(1), O(1));
        CHECK_EQ(c.get(3), O(3));
        CHECK_EQ(c.size(), (size_t)2);
    }

    CASE("random ops vs std::map");
    mt19937_64 rng(1010);
    for (int it = 0; it < 300; it++) {
        bool bad = it % 4 == 0;
        HashMap m(bad);
        map<long long, long long> ref;
        size_t peak = 0;
        int ops = rng() % 400 + 1, range = it % 2 ? 50 : 1000000;
        bool ok = true;
        for (int k = 0; k < ops && ok; k++) {
            long long key = (long long)(rng() % (2 * range)) - range;
            int op = rng() % 10;
            if (op < 5) {
                long long v = (long long)rng();
                m.put(key, v);
                ref[key] = v;
                peak = max(peak, ref.size());
            } else if (op < 8) {
                auto it2 = ref.find(key);
                O e = it2 == ref.end() ? O() : O(it2->second);
                if (m.get(key) != e) { CHECK_EQ(m.get(key), e); ok = false; }
            } else {
                bool e = ref.erase(key) > 0;
                if (m.remove(key) != e) { CHECK_EQ(!e, e); ok = false; }
            }
            if (ok && m.size() != ref.size()) { CHECK_EQ(m.size(), ref.size()); ok = false; }
        }
        if (ok && m.bucketCount() != expectedCap(peak)) { CHECK_EQ(m.bucketCount(), expectedCap(peak)); ok = false; }
        if (!ok) {
            cout << "      (random case " << it << (bad ? ", bad hash" : "") << ")\n";
            break;
        }
        CHECK(true);
    }

    TIMED("1e6 puts + 1e6 gets, patterned keys", 1500) {
        HashMap m;
        for (long long i = 0; i < 1000000; i++) m.put(i << 20, i);
        long long s = 0;
        for (long long i = 0; i < 1000000; i++) s += *m.get(i << 20);
        CHECK_EQ(s, 499999500000LL);
    }

    return th::summary();
}

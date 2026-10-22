#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a13_malloc.cpp"
#undef int  // in case the solution uses #define int long long

// Independent model: an explicit list of segments (start, total length incl. header, free).
struct Model {
    static const int H = 2;
    struct Seg { int start, total; bool free; };
    vector<Seg> segs;
    explicit Model(int n) {
        if (n > H) segs.push_back({0, n, true});
    }
    int malloc(int size) {
        if (size <= 0) return -1;
        for (int i = 0; i < (int)segs.size(); i++) {
            Seg& s = segs[i];
            if (s.free && s.total - H >= size) {
                int leftover = s.total - H - size;
                if (leftover > H) {
                    Seg rest{s.start + H + size, leftover, true};
                    s.total = H + size;
                    s.free = false;
                    int p = s.start + H;
                    segs.insert(segs.begin() + i + 1, rest);
                    return p;
                }
                s.free = false;
                return s.start + H;
            }
        }
        return -1;
    }
    void free(int ptr) {
        for (int i = 0; i < (int)segs.size(); i++) {
            if (segs[i].start + H == ptr) {
                segs[i].free = true;
                if (i + 1 < (int)segs.size() && segs[i + 1].free) {
                    segs[i].total += segs[i + 1].total;
                    segs.erase(segs.begin() + i + 1);
                }
                if (i > 0 && segs[i - 1].free) {
                    segs[i - 1].total += segs[i].total;
                    segs.erase(segs.begin() + i);
                }
                return;
            }
        }
    }
};

int main() {
    CASE("walkthrough n = 20");
    {
        Allocator a(20);
        CHECK_EQ(a.malloc(4), 2);    // [0,6) used, free chunk at 6 (total 14)
        CHECK_EQ(a.malloc(3), 8);    // [6,11) used, free chunk at 11 (total 9)
        CHECK_EQ(a.malloc(5), 13);   // leftover 9-2-5 = 2, not > 2 -> whole chunk
        CHECK_EQ(a.malloc(1), -1);   // full

        CASE("freed hole too small, then reused");
        a.free(8);                   // hole at 6, capacity 3
        CHECK_EQ(a.malloc(4), -1);
        CHECK_EQ(a.malloc(1), 8);    // leftover 3-1 = 2, not > 2 -> whole hole

        CASE("coalesce with previous");
        a.free(2);                   // [0,6) free
        a.free(8);                   // [6,11) free, merges into [0,11): capacity 9
        CHECK_EQ(a.malloc(10), -1);
        CHECK_EQ(a.malloc(9), 2);

        CASE("everything freed -> one big chunk");
        a.free(2);
        a.free(13);                  // merges with previous [0,11) -> [0,20)
        CHECK_EQ(a.malloc(19), -1);
        CHECK_EQ(a.malloc(18), 2);
        a.free(2);

        CASE("invalid sizes");
        CHECK_EQ(a.malloc(0), -1);
        CHECK_EQ(a.malloc(-3), -1);
        CHECK_EQ(a.malloc(18), 2);   // still intact after the invalid calls
    }

    CASE("coalesce with next");
    {
        Allocator a(30);
        int p1 = a.malloc(3), p2 = a.malloc(3), p3 = a.malloc(3);
        CHECK_EQ(vector<int>({p1, p2, p3}), vector<int>({2, 7, 12}));
        a.free(p3);   // merges with the free tail
        a.free(p2);   // merges with next (p3 + tail)
        CHECK_EQ(a.malloc(23), 7);   // 30 - 5 - 2
    }

    CASE("coalesce both sides at once");
    {
        Allocator a(30);
        int p1 = a.malloc(3), p2 = a.malloc(3), p3 = a.malloc(3), p4 = a.malloc(3);
        (void)p4;
        a.free(p1);
        a.free(p3);
        a.free(p2);   // [0,15) should now be one chunk with capacity 13
        CHECK_EQ(a.malloc(13), 2);
    }

    CASE("first fit, not best fit");
    {
        Allocator a(40);
        int p1 = a.malloc(8), p2 = a.malloc(1), p3 = a.malloc(3), p4 = a.malloc(1);
        CHECK_EQ(vector<int>({p1, p2, p3, p4}), vector<int>({2, 12, 15, 20}));
        a.free(p1);   // hole capacity 8 at 2
        a.free(p3);   // hole capacity 3 at 15
        CHECK_EQ(a.malloc(3), 2);    // first fit picks the big hole; leftover 5 > 2 -> split
        CHECK_EQ(a.malloc(3), 7);    // the split remainder (capacity 3)
        CHECK_EQ(a.malloc(3), 15);
    }

    CASE("tiny arenas");
    {
        Allocator a(3);
        CHECK_EQ(a.malloc(1), 2);
        CHECK_EQ(a.malloc(1), -1);
        a.free(2);
        CHECK_EQ(a.malloc(2), -1);
        CHECK_EQ(a.malloc(1), 2);
    }

    CASE("caller writes header-like values into payloads");
    {
        Allocator a(50);
        int p = a.malloc(10);
        CHECK_EQ(p, 2);
        if (p == 2) {  // only touch memory through pointers known to be correct
            for (int i = 0; i < 10; i++) a.at(p + i) = (i % 2 == 0) ? 1 : 1000000;
            int q = a.malloc(10);
            CHECK_EQ(q, 14);
            if (q == 14) {
                for (int i = 0; i < 10; i++) a.at(q + i) = -1;
                a.free(q);
                CHECK_EQ(a.malloc(5), 14);
                for (int i = 0; i < 10; i++) CHECK_EQ(a.at(p + i), (i % 2 == 0) ? 1 : 1000000);
            }
        }
    }

    CASE("random ops vs model + payload integrity");
    mt19937 rng(4242);
    bool bad = false;
    for (int it = 0; it < 400 && !bad; it++) {
        int n = rng() % 120 + 3;
        Allocator a(n);
        Model m(n);
        map<int, pair<int, vector<int>>> live;  // ptr -> (size, pattern)
        for (int op = 0; op < 80 && !bad; op++) {
            if (live.empty() || rng() % 5 < 3) {
                int size = rng() % 14 - 1;  // includes 0 and -1
                int got = a.malloc(size), exp = m.malloc(size);
                if (got != exp) {
                    CHECK_EQ(got, exp);
                    cout << "      malloc(" << size << "), n = " << n << ", random case " << it << ", op " << op << "\n";
                    bad = true;
                    break;
                }
                if (got != -1) {
                    // independent check: inside the arena and disjoint from every live payload
                    bool okRange = got >= 2 && got + size <= n;
                    bool disjoint = true;
                    for (const auto& [p, sp] : live) {
                        if (got < p + sp.first && p < got + size) disjoint = false;
                    }
                    CHECK(okRange);
                    CHECK(disjoint);
                    vector<int> pat(size);
                    for (int& x : pat) x = (int)(rng() % 5) - 2;  // small values look like headers
                    for (int i = 0; i < size; i++) a.at(got + i) = pat[i];
                    live[got] = {size, pat};
                }
            } else {
                auto itl = live.begin();
                advance(itl, rng() % live.size());
                int p = itl->first;
                live.erase(itl);
                a.free(p);
                m.free(p);
            }
            for (const auto& [p, sp] : live) {
                for (int i = 0; i < sp.first; i++) {
                    if (a.at(p + i) != sp.second[i]) {
                        CHECK_EQ(a.at(p + i), sp.second[i]);
                        cout << "      payload of block " << p << " was overwritten at offset " << i << "\n";
                        bad = true;
                        break;
                    }
                }
                if (bad) break;
            }
            if (!bad) CHECK(true);
        }
        if (bad) break;
        // free everything: full coalescing must give back one chunk
        for (const auto& [p, sp] : live) a.free(p);
        if (n > 2) CHECK_EQ(a.malloc(n - 2), 2);
    }

    TIMED("n = 2e5, 4e4 ops with up to ~1000 live blocks", 3000) {
        int n = 200000;
        Allocator a(n);
        vector<int> ptrs;
        for (int op = 0; op < 40000; op++) {
            if (ptrs.size() < 1000 && (ptrs.empty() || rng() % 2 == 0)) {
                int p = a.malloc(rng() % 100 + 1);
                if (p != -1) ptrs.push_back(p);
            } else {
                int i = rng() % ptrs.size();
                a.free(ptrs[i]);
                ptrs[i] = ptrs.back();
                ptrs.pop_back();
            }
        }
        for (int p : ptrs) a.free(p);
        CHECK_EQ(a.malloc(n - 2), 2);
    }

    return th::summary();
}

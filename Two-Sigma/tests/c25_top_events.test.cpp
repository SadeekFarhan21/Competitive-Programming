#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c25_top_events.cpp"
#undef int  // in case the solution uses #define int long long

using VS = vector<string>;

struct Brute {
    int K;
    map<string, long long> counts;
    void consume(const string& k, long long c) { counts[k] = c; }
    VS top() {
        vector<pair<long long, string>> all;
        for (auto& [k, c] : counts) all.push_back({c, k});
        sort(all.begin(), all.end(), [](auto& a, auto& b) {
            if (a.first != b.first) return a.first > b.first;
            return a.second < b.second;
        });
        VS r;
        for (int i = 0; i < (int)all.size() && i < K; i++) r.push_back(all[i].second);
        return r;
    }
};

int main() {
    {
        CASE("nothing consumed");
        TopKEvents t(3);
        CHECK_EQ(t.getTopK(), VS{});
    }
    {
        TopKEvents t(2);
        CASE("fewer keys than K");
        t.consume("a", 5);
        CHECK_EQ(t.getTopK(), VS{"a"});

        CASE("exactly K keys");
        t.consume("b", 3);
        CHECK_EQ(t.getTopK(), (VS{"a", "b"}));

        CASE("new key beats the last slot");
        t.consume("c", 4);
        CHECK_EQ(t.getTopK(), (VS{"a", "c"}));

        CASE("key outside the top K grows past everyone");
        t.consume("b", 10);
        CHECK_EQ(t.getTopK(), (VS{"b", "a"}));

        CASE("tie on count with a key already in the top K");
        t.consume("c", 5);
        CHECK_EQ(t.getTopK(), (VS{"b", "a"}));

        CASE("same count repeated");
        t.consume("b", 10);
        t.consume("a", 5);
        CHECK_EQ(t.getTopK(), (VS{"b", "a"}));

        CASE("tied key with smaller name arrives late");
        t.consume("A", 5);  // "A" < "a"
        CHECK_EQ(t.getTopK(), (VS{"b", "A"}));
    }
    {
        TopKEvents t(2);
        CASE("three-way tie at the K boundary");
        t.consume("z", 5);
        t.consume("y", 5);
        t.consume("x", 5);
        CHECK_EQ(t.getTopK(), (VS{"x", "y"}));
        t.consume("w", 5);
        CHECK_EQ(t.getTopK(), (VS{"w", "x"}));

        CASE("previously cut key moves up by one");
        t.consume("z", 6);
        CHECK_EQ(t.getTopK(), (VS{"z", "w"}));
        t.consume("y", 6);
        CHECK_EQ(t.getTopK(), (VS{"y", "z"}));

        CASE("keys drop out then come back");
        t.consume("x", 100);
        t.consume("w", 100);
        CHECK_EQ(t.getTopK(), (VS{"w", "x"}));
        t.consume("z", 101);
        CHECK_EQ(t.getTopK(), (VS{"z", "w"}));
        t.consume("y", 101);
        CHECK_EQ(t.getTopK(), (VS{"y", "z"}));
    }
    {
        CASE("prefix keys and zero counts");
        TopKEvents t(3);
        t.consume("ab", 0);
        t.consume("a", 0);
        t.consume("abc", 0);
        t.consume("b", 0);
        CHECK_EQ(t.getTopK(), (VS{"a", "ab", "abc"}));
    }
    {
        CASE("counts near 1e18");
        TopKEvents t(2);
        t.consume("big", 1000000000000000000LL);
        t.consume("bigger", 1000000000000000001LL);
        t.consume("small", 999999999999999999LL);
        CHECK_EQ(t.getTopK(), (VS{"bigger", "big"}));
    }
    {
        CASE("K = 100 with 150 keys");
        TopKEvents t(100);
        Brute b{100};
        for (int i = 0; i < 150; i++) {
            string k = "k" + to_string(i);
            long long c = (i * 37) % 60;
            t.consume(k, c);
            b.consume(k, c);
        }
        CHECK_EQ(t.getTopK(), b.top());
    }

    CASE("random streams vs brute force");
    mt19937 rng(100);
    bool reported = false;
    for (int it = 0; it < 500 && !reported; it++) {
        int K = rng() % 6 + 2;
        int nkeys = rng() % 12 + 1;
        TopKEvents t(K);
        Brute b{K};
        vector<long long> cur(nkeys, 0);
        int ops = rng() % 60 + 1;
        string log;
        for (int op = 0; op < ops && !reported; op++) {
            int k = rng() % nkeys;
            cur[k] += rng() % 3;
            string key = string(1, char('a' + k % 5)) + string(k / 5, 'x');
            t.consume(key, cur[k]);
            b.consume(key, cur[k]);
            log += "(" + key + "," + to_string(cur[k]) + ") ";
            VS got = t.getTopK(), exp = b.top();
            if (got != exp) {
                cout << "      K=" << K << " consumed: " << log << "\n";
                CHECK_EQ(got, exp);
                reported = true;
            } else {
                CHECK(true);
            }
        }
    }

    {
        int K = 100;
        TopKEvents t(K);
        vector<pair<string, long long>> ops;
        vector<long long> cur(100000, 0);
        for (int i = 0; i < 100000; i++) {
            int k = rng() % 100000;
            cur[k] += rng() % 1000;
            ops.push_back({"event" + to_string(k), cur[k]});
        }
        size_t sink = 0;
        TIMED("1e5 consumes + 500 getTopK, K = 100, 1e5 keys", 3000) {
            for (int i = 0; i < (int)ops.size(); i++) {
                t.consume(ops[i].first, ops[i].second);
                if (i % 200 == 0) sink += t.getTopK().size();
            }
        }
        CASE("large stream final answer");
        Brute b{K};
        for (auto& [k, c] : ops) b.consume(k, c);
        CHECK_EQ(t.getTopK(), b.top());
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a11_merge_stream.cpp"
#undef int  // in case the solution uses #define int long long

using Out = pair<int, long long>;  // (data, timestamp)

static vector<Element> enc(const vector<pair<long long, long long>>& absAndTs, long long prevAbs = 0) {
    // helper: build a delta-encoded stream from (absolute value, timestamp) pairs
    vector<Element> s;
    for (const auto& [v, ts] : absAndTs) {
        s.push_back({(int32_t)(v - prevAbs), ts});
        prevAbs = v;
    }
    return s;
}

static vector<Out> drain(StreamsMerger& m, int cap) {
    vector<Out> out;
    for (int i = 0; i < cap; i++) {
        auto e = m.getNextElement();
        if (!e) break;
        out.push_back({e->data, e->timestamp});
    }
    return out;
}

static optional<Out> next(StreamsMerger& m) {
    auto e = m.getNextElement();
    if (!e) return nullopt;
    return Out{e->data, e->timestamp};
}

// Independent model: every queued element as (ts, stream, seq, abs); pop the minimum.
struct Model {
    vector<long long> lastPer;
    long long lastOut = 0, seq = 0;
    set<tuple<long long, int, long long, long long>> q;
    void merge(const vector<vector<Element>>& streams) {
        if (lastPer.size() < streams.size()) lastPer.resize(streams.size(), 0);
        for (int i = 0; i < (int)streams.size(); i++) {
            for (const auto& e : streams[i]) {
                lastPer[i] += e.data;
                q.insert({e.timestamp, i, seq++, lastPer[i]});
            }
        }
    }
    optional<Out> next() {
        if (q.empty()) return nullopt;
        auto [ts, i, s, v] = *q.begin();
        q.erase(q.begin());
        Out o{(int)(v - lastOut), ts};
        lastOut = v;
        return o;
    }
};

int main() {
    CASE("empty merger");
    {
        StreamsMerger m;
        CHECK_EQ(next(m), optional<Out>());
        m.mergeStreams({});
        CHECK_EQ(next(m), optional<Out>());
        m.mergeStreams({{}, {}});
        CHECK_EQ(next(m), optional<Out>());
    }

    CASE("two streams, basic merge");
    StreamsMerger m;
    // stream0 absolute: 10@1, 12@4, 11@6   stream1 absolute: 5@2, 9@3, 9@7
    m.mergeStreams({{{10, 1}, {2, 4}, {-1, 6}}, {{5, 2}, {4, 3}, {0, 7}}});
    CHECK_EQ(drain(m, 20), (vector<Out>{{10, 1}, {-5, 2}, {4, 3}, {3, 4}, {-1, 6}, {-2, 7}}));
    CHECK_EQ(next(m), optional<Out>());

    CASE("second call continues per-stream and output deltas");
    // stream0 last abs = 11, +1 -> 12@8; stream1 last abs = 9, -9 -> 0@9. Last output abs = 9.
    m.mergeStreams({{{1, 8}}, {{-9, 9}}});
    CHECK_EQ(drain(m, 20), (vector<Out>{{3, 8}, {-12, 9}}));

    CASE("later call with fewer streams; stream index keeps its state");
    // stream0 last abs = 12 -> +3 -> 15@20. Last output abs = 0.
    m.mergeStreams({{{3, 20}}});
    CHECK_EQ(drain(m, 20), (vector<Out>{{15, 20}}));
    // stream1 last abs = 0, stream2 new (starts at 0)
    m.mergeStreams({{}, {{100, 30}}, {{-50, 25}}});
    CHECK_EQ(drain(m, 20), (vector<Out>{{-65, 25}, {150, 30}}));

    CASE("equal timestamps: lower stream index first, then stream order");
    {
        StreamsMerger t;
        // stream0 abs: 1@5, 3@5   stream1 abs: 2@5   stream2 abs: 7@4
        t.mergeStreams({{{1, 5}, {2, 5}}, {{2, 5}}, {{7, 4}}});
        CHECK_EQ(drain(t, 20), (vector<Out>{{7, 4}, {-6, 5}, {2, 5}, {-1, 5}}));
    }

    CASE("pending elements survive a new mergeStreams call");
    {
        StreamsMerger t;
        t.mergeStreams({{{5, 10}, {1, 11}}});  // abs 5@10, 6@11
        t.mergeStreams({{}, {{7, 1}}});         // stream1 abs 7@1 arrives later but is earlier in time
        CHECK_EQ(next(t), optional<Out>(Out{7, 1}));
        CHECK_EQ(next(t), optional<Out>(Out{-2, 10}));
        t.mergeStreams({{{4, 12}}});  // stream0 abs 6 + 4 = 10@12 (relative to stream's last decoded value)
        CHECK_EQ(next(t), optional<Out>(Out{1, 11}));
        CHECK_EQ(next(t), optional<Out>(Out{4, 12}));
        CHECK_EQ(next(t), optional<Out>());
    }

    CASE("negative values and large timestamps");
    {
        StreamsMerger t;
        long long big = 4'000'000'000'000LL;
        t.mergeStreams({enc({{-100, big}, {-300, big + 2}}), enc({{1000000, big + 1}})});
        CHECK_EQ(drain(t, 20), (vector<Out>{{-100, big}, {1000100, big + 1}, {-1000300, big + 2}}));
    }

    CASE("one stream only: output deltas equal input deltas");
    {
        StreamsMerger t;
        vector<Element> s = {{3, 1}, {-1, 2}, {0, 2}, {7, 9}};
        t.mergeStreams({s});
        CHECK_EQ(drain(t, 20), (vector<Out>{{3, 1}, {-1, 2}, {0, 2}, {7, 9}}));
    }

    CASE("random ops vs model");
    mt19937 rng(2024);
    for (int it = 0; it < 400; it++) {
        StreamsMerger sm;
        Model md;
        int maxStreams = rng() % 6 + 1;
        vector<long long> lastTs(maxStreams, 0);
        bool bad = false;
        for (int op = 0; op < 30 && !bad; op++) {
            if (rng() % 2 == 0) {
                int k = rng() % (maxStreams + 1);
                vector<vector<Element>> streams(k);
                for (int i = 0; i < k; i++) {
                    int len = rng() % 5;
                    for (int j = 0; j < len; j++) {
                        lastTs[i] += rng() % 4;  // non-decreasing, ties allowed
                        streams[i].push_back({(int32_t)((int)(rng() % 201) - 100), lastTs[i]});
                    }
                }
                sm.mergeStreams(streams);
                md.merge(streams);
            } else {
                int pops = rng() % 6;
                for (int p = 0; p < pops; p++) {
                    auto exp = md.next();
                    auto got = next(sm);
                    if (got != exp) {
                        CHECK_EQ(got, exp);
                        cout << "      (random case " << it << ", op " << op << ")\n";
                        bad = true;
                        break;
                    }
                }
            }
        }
        if (bad) break;
        auto exp = md.next();
        while (exp) {
            auto got = next(sm);
            if (got != exp) {
                CHECK_EQ(got, exp);
                bad = true;
                break;
            }
            exp = md.next();
        }
        if (bad) break;
        CHECK_EQ(next(sm), optional<Out>());
    }

    TIMED("1000 streams x 1000 elements", 3000) {
        StreamsMerger t;
        vector<vector<Element>> streams(1000);
        for (int i = 0; i < 1000; i++) {
            long long ts = i;
            for (int j = 0; j < 1000; j++) {
                ts += rng() % 1000 + 1;
                streams[i].push_back({(int32_t)((int)(rng() % 21) - 10), ts});
            }
        }
        t.mergeStreams(streams);
        long long cnt = 0, prevTs = LLONG_MIN;
        bool ordered = true;
        auto e = t.getNextElement();
        while (e) {
            cnt++;
            if (e->timestamp < prevTs) ordered = false;
            prevTs = e->timestamp;
            if (cnt > 1000005) break;
            e = t.getNextElement();
        }
        CHECK_EQ(cnt, 1000000LL);
        CHECK(ordered);
    }

    return th::summary();
}

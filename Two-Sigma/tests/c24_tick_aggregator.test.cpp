#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c24_tick_aggregator.cpp"
#undef int  // in case the solution uses #define int long long

using BarT = tuple<double, double, double, double, double>;  // open, high, low, close, vwap

static optional<BarT> asTuple(const optional<Bar>& b) {
    if (!b) return nullopt;
    return BarT{b->open, b->high, b->low, b->close, b->vwap};
}

static bool sameBar(const optional<BarT>& a, const optional<BarT>& b) {
    if (a.has_value() != b.has_value()) return false;
    if (!a) return true;
    auto close = [](double x, double y) { return fabs(x - y) <= 1e-9 * max(1.0, fabs(y)); };
    return close(get<0>(*a), get<0>(*b)) && close(get<1>(*a), get<1>(*b)) && close(get<2>(*a), get<2>(*b)) &&
           close(get<3>(*a), get<3>(*b)) && close(get<4>(*a), get<4>(*b));
}

#define CHECK_BAR(agg, sym, t, expected)                                                         \
    do {                                                                                         \
        optional<BarT> th_got = asTuple((agg).getBar((sym), (t)));                               \
        optional<BarT> th_exp = (expected);                                                      \
        bool th_ok = sameBar(th_got, th_exp);                                                    \
        th::report(th_ok, __FILE__, __LINE__,                                                    \
                   th_ok ? "" : string("getBar(") + sym + ", " + to_string(t) + ")  (o,h,l,c,vwap)" + \
                                    "\n      got:      " + th::str(th_got) +                     \
                                    "\n      expected: " + th::str(th_exp));                     \
    } while (0)

static optional<BarT> B(double o, double h, double l, double c, double v) { return BarT{o, h, l, c, v}; }
static const optional<BarT> NONE = nullopt;

struct Brute {
    long long duration;
    map<string, long long> mx;
    map<string, vector<pair<long long, double>>> ticks;  // in arrival order
    void ingest(const string& s, double p, long long ts) {
        if (mx.count(s) && ts < mx[s] - 500) return;
        if (!mx.count(s) || ts > mx[s]) mx[s] = ts;
        ticks[s].push_back({ts, p});
    }
    optional<BarT> bar(const string& s, long long t) {
        long long idx = t / duration;
        vector<pair<long long, double>> in;
        for (auto& [ts, p] : ticks[s]) {
            if (ts / duration == idx) in.push_back({ts, p});
        }
        if (in.empty()) return nullopt;
        int oi = 0, ci = 0;
        double h = -1e18, l = 1e18, sum = 0;
        for (int i = 0; i < (int)in.size(); i++) {
            if (in[i].first < in[oi].first) oi = i;
            if (in[i].first >= in[ci].first) ci = i;
            h = max(h, in[i].second);
            l = min(l, in[i].second);
            sum += in[i].second;
        }
        return BarT{in[oi].second, h, l, in[ci].second, sum / in.size()};
    }
};

int main() {
    {
        CASE("empty aggregator");
        TickAggregator agg(1000);
        CHECK_BAR(agg, "AAPL", 0, NONE);
    }
    {
        TickAggregator agg(1000);
        CASE("single tick bar");
        agg.ingest("AAPL", 100, 1000);
        CHECK_BAR(agg, "AAPL", 1000, B(100, 100, 100, 100, 100));

        CASE("query times inside and outside the bar");
        CHECK_BAR(agg, "AAPL", 1999, B(100, 100, 100, 100, 100));
        CHECK_BAR(agg, "AAPL", 999, NONE);
        CHECK_BAR(agg, "AAPL", 2000, NONE);

        CASE("ticks at 1500, 1999, 2000");
        agg.ingest("AAPL", 105, 1500);
        agg.ingest("AAPL", 98, 1999);
        agg.ingest("AAPL", 101, 2000);
        CHECK_BAR(agg, "AAPL", 1000, B(100, 105, 98, 98, 101));
        CHECK_BAR(agg, "AAPL", 2000, B(101, 101, 101, 101, 101));

        CASE("tick exactly 500 ms behind the latest");
        agg.ingest("AAPL", 99, 1500);
        CHECK_BAR(agg, "AAPL", 1000, B(100, 105, 98, 98, 100.5));

        CASE("tick 501 ms behind the latest");
        agg.ingest("AAPL", 200, 1499);
        CHECK_BAR(agg, "AAPL", 1000, B(100, 105, 98, 98, 100.5));

        CASE("unknown symbol");
        CHECK_BAR(agg, "MSFT", 1000, NONE);
    }
    {
        TickAggregator agg(1000);
        CASE("second tick has an earlier timestamp");
        agg.ingest("MSFT", 50, 1200);
        agg.ingest("MSFT", 51, 1100);
        CHECK_BAR(agg, "MSFT", 1000, B(51, 51, 50, 50, 50.5));

        CASE("same timestamp as current open, arriving later");
        agg.ingest("MSFT", 60, 1100);
        CHECK_BAR(agg, "MSFT", 1000, B(51, 60, 50, 50, 161.0 / 3.0));

        CASE("new latest tick in the bar");
        agg.ingest("MSFT", 53, 1999);
        CHECK_BAR(agg, "MSFT", 1000, B(51, 60, 50, 53, 53.5));

        CASE("same timestamp as current close, arriving later");
        agg.ingest("MSFT", 40, 1999);
        CHECK_BAR(agg, "MSFT", 1500, B(51, 60, 40, 40, 50.8));

        CASE("tick in the next bar, then one 500 ms behind it");
        agg.ingest("MSFT", 52, 2100);
        CHECK_BAR(agg, "MSFT", 2000, B(52, 52, 52, 52, 52));
        agg.ingest("MSFT", 7, 1600);
        CHECK_BAR(agg, "MSFT", 1000, B(51, 60, 7, 40, 43.5));

        CASE("ticks 501+ ms late");
        agg.ingest("MSFT", 99, 1599);
        agg.ingest("MSFT", 1, 0);
        CHECK_BAR(agg, "MSFT", 1000, B(51, 60, 7, 40, 43.5));
        CHECK_BAR(agg, "MSFT", 0, NONE);
    }
    {
        TickAggregator agg(1000);
        CASE("two symbols far apart in time");
        agg.ingest("A", 10, 10000);
        agg.ingest("B", 20, 100);
        CHECK_BAR(agg, "B", 0, B(20, 20, 20, 20, 20));
        agg.ingest("A", 11, 9499);
        CHECK_BAR(agg, "A", 9000, NONE);
        agg.ingest("A", 12, 9500);
        CHECK_BAR(agg, "A", 9999, B(12, 12, 12, 12, 12));
    }
    {
        CASE("duration 1 and 60000");
        TickAggregator one(1);
        one.ingest("X", 3, 5);
        one.ingest("X", 4, 5);
        one.ingest("X", 9, 6);
        CHECK_BAR(one, "X", 5, B(3, 4, 3, 4, 3.5));
        CHECK_BAR(one, "X", 6, B(9, 9, 9, 9, 9));
        TickAggregator minute(60000);
        minute.ingest("X", 1.5, 59999);
        minute.ingest("X", 2.5, 60000);
        minute.ingest("X", 0.5, 59600);
        CHECK_BAR(minute, "X", 0, B(0.5, 1.5, 0.5, 1.5, 1.0));
        CHECK_BAR(minute, "X", 119999, B(2.5, 2.5, 2.5, 2.5, 2.5));
    }
    {
        CASE("negative and fractional prices");
        TickAggregator agg(10);
        agg.ingest("S", -2.25, 3);
        agg.ingest("S", -1.75, 4);
        CHECK_BAR(agg, "S", 0, B(-2.25, -1.75, -2.25, -1.75, -2.0));
    }

    CASE("random ticks vs brute force");
    mt19937 rng(500);
    bool reported = false;
    for (int it = 0; it < 300 && !reported; it++) {
        long long durs[] = {1, 7, 100, 250, 1000};
        long long dur = durs[rng() % 5];
        TickAggregator agg(dur);
        Brute br{dur};
        vector<string> syms = {"A", "B", "C"};
        long long clock = 1000;
        int n = rng() % 80 + 1;
        for (int k = 0; k < n && !reported; k++) {
            clock += rng() % 200;
            string s = syms[rng() % 3];
            long long ts = clock - (long long)(rng() % 800);
            if (ts < 0) ts = 0;
            double p = (double)(rng() % 50) + 0.25 * (rng() % 4);
            agg.ingest(s, p, ts);
            br.ingest(s, p, ts);
            string qs = syms[rng() % 3];
            long long qt = rng() % (clock + 100);
            optional<BarT> got = asTuple(agg.getBar(qs, qt)), exp = br.bar(qs, qt);
            if (!sameBar(got, exp)) {
                cout << "      after tick #" << k << " (" << s << ", " << p << ", " << ts << "), duration " << dur
                     << ", iteration " << it << "\n";
                CHECK_BAR(agg, qs, qt, exp);
                reported = true;
            } else {
                CHECK(true);
            }
        }
    }

    {
        TickAggregator agg(1000);
        vector<tuple<string, double, long long>> ticks;
        vector<string> syms;
        for (int i = 0; i < 200; i++) syms.push_back("SYM" + to_string(i));
        long long clock = 0;
        for (int i = 0; i < 100000; i++) {
            clock += rng() % 3;
            long long ts = max(0LL, clock - (long long)(rng() % 700));
            ticks.push_back({syms[rng() % syms.size()], (double)(rng() % 1000), ts});
        }
        double sink = 0;
        TIMED("1e5 ticks + 1e3 queries, 200 symbols", 3000) {
            for (int i = 0; i < (int)ticks.size(); i++) {
                auto& [s, p, ts] = ticks[i];
                agg.ingest(s, p, ts);
                if (i % 100 == 0) {
                    auto b = agg.getBar(s, ts);
                    if (b) sink += b->vwap;
                }
            }
        }
    }

    return th::summary();
}

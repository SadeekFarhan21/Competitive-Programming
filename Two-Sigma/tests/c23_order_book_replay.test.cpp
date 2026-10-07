#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c23_order_book_replay.cpp"
#undef int  // in case the solution uses #define int long long

static Event ADD(string id, string side, int price, int qty, long long ts) {
    Event e;
    e.type = "ADD";
    e.orderId = id;
    e.side = side;
    e.price = price;
    e.quantity = qty;
    e.timestamp = ts;
    return e;
}
static Event CANCEL(string id, long long ts) {
    Event e;
    e.type = "CANCEL";
    e.orderId = id;
    e.timestamp = ts;
    return e;
}
static Event TRADE(string id, int price, int qty, long long ts) {
    Event e;
    e.type = "TRADE";
    e.orderId = id;
    e.price = price;
    e.quantity = qty;
    e.timestamp = ts;
    return e;
}

struct Brute {
    struct O { string side; int price, qty; };
    map<string, O> live;
    vector<tuple<long long, int, int>> trades;
    void process(const Event& e) {
        if (e.type == "ADD") {
            live[e.orderId] = {e.side, e.price, e.quantity};
        } else if (e.type == "CANCEL") {
            live.erase(e.orderId);
        } else {
            auto it = live.find(e.orderId);
            if (it == live.end()) return;
            int q = min(e.quantity, it->second.qty);
            if (q <= 0) return;
            it->second.qty -= q;
            trades.push_back({e.timestamp, e.price, q});
            if (it->second.qty == 0) live.erase(it);
        }
    }
    optional<int> best(const string& side) {
        optional<int> r;
        for (auto& [id, o] : live) {
            if (o.side != side) continue;
            if (!r || (side == "BUY" && o.price > *r) || (side == "SELL" && o.price < *r)) r = o.price;
        }
        return r;
    }
    double vwap(long long a, long long b) {
        long double pv = 0;
        long long q = 0;
        for (auto& [ts, p, qq] : trades) {
            if (ts >= a && ts <= b) {
                pv += (long double)p * qq;
                q += qq;
            }
        }
        if (q == 0) return 0.0;
        return (double)(pv / q);
    }
};

int main() {
    {
        CASE("empty book");
        OrderBookReplayer ob;
        CHECK_EQ(ob.bestBid(), optional<int>());
        CHECK_EQ(ob.bestAsk(), optional<int>());
        CHECK_NEAR(ob.vwap(0, 1000000), 0.0, 1e-9);
    }
    {
        CASE("walkthrough");
        OrderBookReplayer ob;
        ob.process(ADD("b1", "BUY", 100, 10, 1));
        ob.process(ADD("b2", "BUY", 101, 5, 2));
        ob.process(ADD("s1", "SELL", 105, 7, 3));
        ob.process(ADD("s2", "SELL", 103, 3, 4));
        CHECK_EQ(ob.bestBid(), optional<int>(101));
        CHECK_EQ(ob.bestAsk(), optional<int>(103));

        CASE("trade fills all of s2");
        ob.process(TRADE("s2", 103, 3, 5));
        CHECK_EQ(ob.bestAsk(), optional<int>(105));

        CASE("trade fills part of b2");
        ob.process(TRADE("b2", 101, 2, 6));
        CHECK_EQ(ob.bestBid(), optional<int>(101));

        CASE("cancel b2 after a partial fill");
        ob.process(CANCEL("b2", 7));
        CHECK_EQ(ob.bestBid(), optional<int>(100));

        CASE("trade at a price different from the order price");
        ob.process(TRADE("b1", 99, 4, 8));
        CHECK_EQ(ob.bestBid(), optional<int>(100));
        CHECK_NEAR(ob.vwap(0, 100), 907.0 / 9.0, 1e-9);
        CHECK_NEAR(ob.vwap(5, 5), 103.0, 1e-9);
        CHECK_NEAR(ob.vwap(6, 8), 598.0 / 6.0, 1e-9);
        CHECK_NEAR(ob.vwap(1, 4), 0.0, 1e-9);

        CASE("trade quantity larger than remaining");
        ob.process(TRADE("s1", 105, 100, 9));
        CHECK_EQ(ob.bestAsk(), optional<int>());
        CHECK_NEAR(ob.vwap(9, 9), 105.0, 1e-9);
        CHECK_NEAR(ob.vwap(8, 9), (396.0 + 735.0) / 11.0, 1e-9);

        CASE("cancel/trade with unknown or finished ids");
        ob.process(CANCEL("nope", 10));
        ob.process(CANCEL("s1", 10));
        ob.process(TRADE("nope", 500, 5, 10));
        ob.process(TRADE("s2", 500, 5, 10));
        CHECK_NEAR(ob.vwap(10, 10), 0.0, 1e-9);
        CHECK_EQ(ob.bestBid(), optional<int>(100));
        CHECK_EQ(ob.bestAsk(), optional<int>());

        CASE("windows touching trade timestamps");
        CHECK_NEAR(ob.vwap(5, 6), (309.0 + 202.0) / 5.0, 1e-9);
        CHECK_NEAR(ob.vwap(6, 6), 101.0, 1e-9);
    }
    {
        CASE("two orders on one level");
        OrderBookReplayer ob;
        ob.process(ADD("a", "BUY", 50, 5, 1));
        ob.process(ADD("b", "BUY", 50, 5, 2));
        ob.process(ADD("c", "SELL", 60, 1, 3));
        ob.process(ADD("d", "SELL", 55, 1, 4));
        ob.process(CANCEL("a", 5));
        CHECK_EQ(ob.bestBid(), optional<int>(50));
        ob.process(TRADE("b", 50, 5, 6));
        CHECK_EQ(ob.bestBid(), optional<int>());
        CHECK_EQ(ob.bestAsk(), optional<int>(55));
        ob.process(CANCEL("d", 7));
        CHECK_EQ(ob.bestAsk(), optional<int>(60));
    }
    {
        CASE("many trades at one timestamp");
        OrderBookReplayer ob;
        ob.process(ADD("a", "SELL", 10, 100, 1));
        ob.process(TRADE("a", 10, 1, 5));
        ob.process(TRADE("a", 20, 3, 5));
        ob.process(TRADE("a", 30, 1, 5));
        CHECK_NEAR(ob.vwap(5, 5), (10.0 + 60.0 + 30.0) / 5.0, 1e-9);
        CHECK_NEAR(ob.vwap(4, 4), 0.0, 1e-9);
        CHECK_NEAR(ob.vwap(6, 100), 0.0, 1e-9);
    }
    {
        CASE("price 1e6 with quantity 1e6");
        OrderBookReplayer ob;
        ob.process(ADD("a", "SELL", 1000000, 1000000, 1));
        ob.process(TRADE("a", 1000000, 1000000, 2));
        ob.process(ADD("b", "SELL", 3, 1000000, 3));
        ob.process(TRADE("b", 3, 1000000, 4));
        CHECK_NEAR(ob.vwap(0, 10), (1e12 + 3e6) / 2e6, 1e-9);
    }

    CASE("random events vs brute force");
    mt19937 rng(1801);
    bool reported = false;
    for (int it = 0; it < 400 && !reported; it++) {
        OrderBookReplayer ob;
        Brute br;
        long long ts = 0;
        int nextId = 0;
        int ops = rng() % 60 + 1;
        for (int k = 0; k < ops && !reported; k++) {
            ts += rng() % 3;
            Event e;
            int r = rng() % 10;
            string id = "o" + to_string(rng() % (nextId + 2));
            if (r < 5) {
                string side = "BUY";
                if (rng() % 2) side = "SELL";
                e = ADD("o" + to_string(nextId++), side, rng() % 10 + 95, rng() % 10 + 1, ts);
            } else if (r < 7) {
                e = CANCEL(id, ts);
            } else {
                e = TRADE(id, rng() % 20 + 90, rng() % 12 + 1, ts);
            }
            ob.process(e);
            br.process(e);
            long long a = rng() % (ts + 2), b = a + rng() % 6;
            bool ok = ob.bestBid() == br.best("BUY") && ob.bestAsk() == br.best("SELL") &&
                      fabs(ob.vwap(a, b) - br.vwap(a, b)) <= 1e-9 * max(1.0, br.vwap(a, b));
            if (!ok) {
                cout << "      after event #" << k << " (" << e.type << " " << e.orderId << "), seed iteration " << it << "\n";
                CHECK_EQ(ob.bestBid(), br.best("BUY"));
                CHECK_EQ(ob.bestAsk(), br.best("SELL"));
                CHECK_NEAR(ob.vwap(a, b), br.vwap(a, b), 1e-9);
                reported = true;
            } else {
                CHECK(true);
            }
        }
    }

    {
        OrderBookReplayer ob;
        Brute br;
        vector<Event> evs;
        long long ts = 0;
        int n = 100000;
        for (int i = 0; i < n; i++) {
            ts += rng() % 2;
            int r = rng() % 3;
            if (r == 0 || i < 10) {
                string side = "BUY";
                if (rng() % 2) side = "SELL";
                evs.push_back(ADD("x" + to_string(i), side, rng() % 1000 + 1, rng() % 100 + 1, ts));
            } else if (r == 1) {
                evs.push_back(CANCEL("x" + to_string(rng() % i), ts));
            } else {
                evs.push_back(TRADE("x" + to_string(rng() % i), rng() % 1000 + 1, rng() % 50 + 1, ts));
            }
        }
        vector<pair<long long, long long>> qs;
        for (int i = 0; i < 1000; i++) {
            long long a = rng() % (ts + 1);
            qs.push_back({a, a + rng() % (ts + 1)});
        }
        double sink = 0;
        TIMED("1e5 events + 1e3 bid/ask + 1e3 vwap queries", 3000) {
            for (int i = 0; i < (int)evs.size(); i++) {
                ob.process(evs[i]);
                if (i % 100 == 0 && ob.bestBid()) sink += *ob.bestBid();
                if (i % 100 == 0 && ob.bestAsk()) sink += *ob.bestAsk();
            }
            for (auto& [a, b] : qs) sink += ob.vwap(a, b);
        }
        CASE("large run spot checks");
        for (auto& e : evs) br.process(e);
        for (int i = 0; i < 20; i++) {
            auto [a, b] = qs[i];
            CHECK_NEAR(ob.vwap(a, b), br.vwap(a, b), 1e-9);
        }
        CHECK_EQ(ob.bestBid(), br.best("BUY"));
        CHECK_EQ(ob.bestAsk(), br.best("SELL"));
    }

    return th::summary();
}

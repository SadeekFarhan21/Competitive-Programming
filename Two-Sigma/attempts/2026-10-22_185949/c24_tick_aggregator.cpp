// C24. Real-Time Tick Aggregator
//
// Ingest (symbol, price, timestamp_ms) ticks that may arrive up to 500 ms late
// and answer OHLC + VWAP queries for bars of fixed duration (unit volume per tick).
//
// Rules:
//   - Bar index = floor(ts / duration). getBar(sym, t) returns the bar with index
//     floor(t / duration) (t need not be aligned). Timestamps are >= 0.
//   - Per symbol, a tick with ts < (max ts accepted so far for that symbol) - 500 is
//     DROPPED (ts == max - 500 is still accepted). Dropped ticks change nothing.
//   - open  = price of the tick with the smallest ts in the bar (tie: first to arrive)
//     close = price of the tick with the largest ts in the bar (tie: last to arrive)
//   - high/low = max/min price; vwap = mean price (unit volume).
//   - No ticks in that bar (or unknown symbol) -> nullopt.
//
// Constraints: up to 1.3e5 ticks interleaved with up to 5e4 queries, up to 200 symbols;
// prices are multiples of 0.25 (may be negative).
//
// Input: first line is the bar duration in ms; then one command per line until
// end of input:
//   TICK <symbol> <price> <ts>
//   BAR <symbol> <t>   -> prints "open high low close vwap" (6 decimals), or NONE
// Output: one line per BAR command.
#include <bits/stdc++.h>
using namespace std;

struct Bar {
    double open = 0, high = 0, low = 0, close = 0, vwap = 0;
};

class TickAggregator {
public:
    explicit TickAggregator(long long barDurationMs) {
        // your code here
    }

    void ingest(const string& symbol, double price, long long tsMs) {
        // your code here
    }

    optional<Bar> getBar(const string& symbol, long long tStart) {
        // your code here
        return nullopt;
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long duration;
    cin >> duration;
    TickAggregator agg(duration);
    string cmd;
    cout << fixed << setprecision(6);
    while (cin >> cmd) {
        if (cmd == "TICK") {
            string sym;
            double price;
            long long ts;
            cin >> sym >> price >> ts;
            agg.ingest(sym, price, ts);
        } else if (cmd == "BAR") {
            string sym;
            long long t;
            cin >> sym >> t;
            optional<Bar> b = agg.getBar(sym, t);
            if (b) {
                cout << b->open << " " << b->high << " " << b->low << " " << b->close << " " << b->vwap << "\n";
            } else {
                cout << "NONE\n";
            }
        }
    }
}
#endif

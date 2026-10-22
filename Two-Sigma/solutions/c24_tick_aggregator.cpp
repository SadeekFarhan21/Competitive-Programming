// Reference solution for C24. Spoilers.
//
// Key ideas:
//   1. Late-tick filter: per symbol remember the largest timestamp accepted so far.
//      Drop a tick if ts < maxTs - 500 (ts == maxTs - 500 is still fine).
//      A dropped tick changes nothing, not even maxTs.
//   2. A bar is identified by (symbol, ts / duration). Keep one running accumulator
//      per bar: we never need the individual ticks, only open/high/low/close/sum/count.
//   3. Ticks can arrive out of order inside a bar, so open/close are decided by
//      timestamp, not by arrival:
//        open  = smallest ts, update on STRICT <  -> the first arrival wins a tie
//        close = largest ts,  update on >=        -> the last arrival wins a tie
//   4. vwap = sum / count (every tick has volume 1).
//
// Cost: O(1) average per tick (hash map lookups); O(1) per query; memory O(number of bars).
#include <bits/stdc++.h>
using namespace std;

struct Bar {
    double open = 0, high = 0, low = 0, close = 0, vwap = 0;
};

class TickAggregator {
public:
    explicit TickAggregator(long long barDurationMs) : duration(barDurationMs) {}

    void ingest(const string& symbol, double price, long long tsMs) {
        // idea 1: drop ticks that are too late for this symbol
        auto seen = maxTs.find(symbol);
        if (seen == maxTs.end()) {
            maxTs[symbol] = tsMs;
        } else {
            if (tsMs < seen->second - 500) {
                return;
            }
            seen->second = max(seen->second, tsMs);
        }

        // idea 2: update the bar this tick falls into
        Accumulator& bar = bars[symbol][tsMs / duration];

        // idea 3: open/close by timestamp, with the tie rules
        if (tsMs < bar.firstTs) {
            bar.firstTs = tsMs;
            bar.open = price;
        }
        if (tsMs >= bar.lastTs) {
            bar.lastTs = tsMs;
            bar.close = price;
        }
        bar.high = max(bar.high, price);
        bar.low = min(bar.low, price);
        bar.sum += price;
        bar.count++;
    }

    optional<Bar> getBar(const string& symbol, long long tStart) {
        auto symbolBars = bars.find(symbol);
        if (symbolBars == bars.end()) {
            return nullopt;
        }
        // tStart need not be aligned: it names the bar it falls into
        auto found = symbolBars->second.find(tStart / duration);
        if (found == symbolBars->second.end()) {
            return nullopt;
        }
        const Accumulator& acc = found->second;
        Bar result;
        result.open = acc.open;
        result.high = acc.high;
        result.low = acc.low;
        result.close = acc.close;
        result.vwap = acc.sum / acc.count;  // idea 4
        return result;
    }

private:
    struct Accumulator {
        long long firstTs = LLONG_MAX;  // so the first tick always becomes open
        long long lastTs = LLONG_MIN;   // and close
        double open = 0, close = 0;
        double high = -1e18, low = 1e18;  // prices may be negative
        double sum = 0;
        int count = 0;
    };

    long long duration;
    unordered_map<string, unordered_map<long long, Accumulator>> bars;  // symbol -> bar index -> acc
    unordered_map<string, long long> maxTs;                             // symbol -> largest accepted ts
};

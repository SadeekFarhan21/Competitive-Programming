// Reference solution for C23. Spoilers.
//
// Key ideas:
//   1. orders: id -> the resting order (side, price, remaining quantity).
//   2. Price levels: map<price, total qty>. Bids sorted high -> low (greater<>), asks low -> high,
//      so the best price is always begin(). Erase a level when it reaches 0.
//   3. Every ADD / CANCEL / TRADE is just "change the quantity at one level" (changeLevel).
//   4. VWAP: trades arrive in time order, so keep prefix sums of price*qty and of qty.
//      For a window [a, b], lower_bound(a) .. upper_bound(b) gives the trade range,
//      and VWAP = (PV[hi] - PV[lo]) / (Q[hi] - Q[lo]). long double for price*qty sums.
//
// Cost: O(log P) per event (P = price levels), O(log T) per VWAP query (T = trades).
#include <bits/stdc++.h>
using namespace std;

struct Event {
    string type;
    string orderId;
    string side;
    int price = 0;
    int quantity = 0;
    long long timestamp = 0;
};

class OrderBookReplayer {
public:
    void process(const Event& e) {
        if (e.type == "ADD") {
            orders[e.orderId] = e;
            changeLevel(e.side, e.price, e.quantity);
        } else if (e.type == "CANCEL") {
            auto it = orders.find(e.orderId);
            if (it == orders.end()) {
                return;  // unknown or already gone: ignore
            }
            const Event& o = it->second;
            changeLevel(o.side, o.price, -o.quantity);
            orders.erase(it);
        } else if (e.type == "TRADE") {
            auto it = orders.find(e.orderId);
            if (it == orders.end()) {
                return;  // unknown id: ignore, no trade recorded
            }
            Event& o = it->second;
            int filled = min(e.quantity, o.quantity);
            if (filled <= 0) {
                return;
            }
            changeLevel(o.side, o.price, -filled);  // the book level is the order's RESTING price
            o.quantity -= filled;
            if (o.quantity == 0) {
                orders.erase(it);
            }
            recordTrade(e.timestamp, e.price, filled);  // the trade itself is at the EVENT's price
        }
    }

    optional<int> bestBid() const {
        if (bids.empty()) return nullopt;
        return bids.begin()->first;  // highest bid
    }

    optional<int> bestAsk() const {
        if (asks.empty()) return nullopt;
        return asks.begin()->first;  // lowest ask
    }

    double vwap(long long windowStart, long long windowEnd) {
        if (windowStart > windowEnd) {
            return 0.0;
        }
        // trades with windowStart <= ts <= windowEnd are indices [lo, hi)
        int lo = lower_bound(tradeTs.begin(), tradeTs.end(), windowStart) - tradeTs.begin();
        int hi = upper_bound(tradeTs.begin(), tradeTs.end(), windowEnd) - tradeTs.begin();
        long long qty = prefQty[hi] - prefQty[lo];
        if (qty == 0) {
            return 0.0;
        }
        return (double)((prefPriceQty[hi] - prefPriceQty[lo]) / qty);
    }

private:
    unordered_map<string, Event> orders;  // live orders, quantity = remaining
    map<int, int, greater<int>> bids;     // price -> total qty, best (highest) first
    map<int, int> asks;                   // price -> total qty, best (lowest) first
    vector<long long> tradeTs;            // trade timestamps, non-decreasing
    vector<long double> prefPriceQty{0};  // prefPriceQty[i] = sum of price*qty of the first i trades
    vector<long long> prefQty{0};         // prefQty[i] = sum of qty of the first i trades

    void changeLevel(const string& side, int price, int delta) {
        if (side == "BUY") {
            bids[price] += delta;
            if (bids[price] == 0) bids.erase(price);
        } else {
            asks[price] += delta;
            if (asks[price] == 0) asks.erase(price);
        }
    }

    void recordTrade(long long ts, int price, int qty) {
        tradeTs.push_back(ts);
        prefPriceQty.push_back(prefPriceQty.back() + (long double)price * qty);
        prefQty.push_back(prefQty.back() + qty);
    }
};

// C23. Order Book Replay and VWAP
//
// Replay ADD / CANCEL / TRADE events for one instrument, maintain the book, and
// answer bestBid(), bestAsk() and VWAP queries over executed trades.
//
// Rules:
//   - ADD rests an order (orderId, side BUY/SELL, price, quantity). Ids are unique.
//   - CANCEL removes whatever remains of the order. Unknown / already-gone id -> ignored.
//   - TRADE executes min(quantity, remaining) of resting order `orderId` at the
//     EVENT's price, reduces the order (removing it at 0) and records a trade
//     (timestamp, event price, executed qty). Unknown id -> ignored, no trade recorded.
//   - bestBid() = highest price with resting BUY quantity, bestAsk() = lowest price
//     with resting SELL quantity; nullopt if that side is empty.
//   - vwap(a, b) = sum(price * qty) / sum(qty) over trades with a <= timestamp <= b;
//     no trades in the window -> 0.0.
//
// Constraints: event timestamps are non-decreasing; up to 1.5e5 events interleaved
// with up to 3e4 BID/ASK/VWAP queries; prices up to 1e6, quantities up to 1e9.
//
// Input: one command per line, until end of input:
//   ADD <id> <BUY|SELL> <price> <qty> <ts>
//   CANCEL <id>
//   TRADE <id> <price> <qty> <ts>
//   BID            -> prints bestBid(), or NONE
//   ASK            -> prints bestAsk(), or NONE
//   VWAP <a> <b>   -> prints vwap(a, b) with 6 decimals
// Output: one line per BID / ASK / VWAP command.
#include <bits/stdc++.h>
using namespace std;

struct Event {
    string type;      // ADD, CANCEL, TRADE
    string orderId;
    string side;      // BUY or SELL (ADD only)
    int price = 0;
    int quantity = 0;
    long long timestamp = 0;
};

class OrderBookReplayer {
public:
    void process(const Event& e) {
        // your code here
    }

    optional<int> bestBid() const {
        // your code here
        return nullopt;
    }

    optional<int> bestAsk() const {
        // your code here
        return nullopt;
    }

    double vwap(long long windowStart, long long windowEnd) {
        // your code here
        return 0.0;
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OrderBookReplayer book;
    string cmd;
    cout << fixed << setprecision(6);
    while (cin >> cmd) {
        if (cmd == "ADD") {
            Event e;
            e.type = "ADD";
            cin >> e.orderId >> e.side >> e.price >> e.quantity >> e.timestamp;
            book.process(e);
        } else if (cmd == "CANCEL") {
            Event e;
            e.type = "CANCEL";
            cin >> e.orderId;
            book.process(e);
        } else if (cmd == "TRADE") {
            Event e;
            e.type = "TRADE";
            cin >> e.orderId >> e.price >> e.quantity >> e.timestamp;
            book.process(e);
        } else if (cmd == "BID" || cmd == "ASK") {
            optional<int> p;
            if (cmd == "BID") {
                p = book.bestBid();
            } else {
                p = book.bestAsk();
            }
            if (p) {
                cout << *p << "\n";
            } else {
                cout << "NONE\n";
            }
        } else if (cmd == "VWAP") {
            long long a, b;
            cin >> a >> b;
            cout << book.vwap(a, b) << "\n";
        }
    }
}
#endif

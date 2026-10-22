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

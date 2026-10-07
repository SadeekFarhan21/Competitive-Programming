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

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    StreamsMerger merger;
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "MERGE") {
            int k;
            cin >> k;
            vector<vector<Element>> streams(k);
            for (auto& s : streams) {
                int m;
                cin >> m;
                s.resize(m);
                for (auto& e : s) {
                    long long d;
                    cin >> d >> e.timestamp;
                    e.data = (int32_t)d;
                }
            }
            merger.mergeStreams(streams);
        } else if (cmd == "NEXT") {
            optional<Element> e = merger.getNextElement();
            if (e) {
                cout << e->data << " " << e->timestamp << "\n";
            } else {
                cout << "NONE\n";
            }
        } else if (cmd == "DRAIN") {
            long long c;
            cin >> c;
            long long popped = 0;
            unsigned long long hash = 0;
            while (popped < c) {
                optional<Element> e = merger.getNextElement();
                if (!e) {
                    break;
                }
                hash = hash * 1000003ULL + (unsigned long long)(long long)e->data;
                hash = hash * 1000003ULL + (unsigned long long)e->timestamp;
                popped++;
            }
            cout << popped << " " << hash << "\n";
        }
    }
}
#endif

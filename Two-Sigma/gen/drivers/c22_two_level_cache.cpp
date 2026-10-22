// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int l1, l2, s;
    cin >> l1 >> l2 >> s;
    unordered_map<int, int> store;
    for (int i = 0; i < s; i++) {
        int k, v;
        cin >> k >> v;
        store[k] = v;
    }
    TwoLevelCache cache(l1, l2, store);
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "GET") {
            int k;
            cin >> k;
            cout << cache.get(k) << "\n";
        } else if (cmd == "PUT") {
            int k, v;
            cin >> k >> v;
            cache.put(k, v);
        } else if (cmd == "FLUSH") {
            cache.flush();
        } else if (cmd == "STORE") {
            map<int, int> sorted(store.begin(), store.end());
            if (sorted.empty()) {
                cout << "EMPTY";
            }
            bool first = true;
            for (const auto& [k, v] : sorted) {
                if (!first) {
                    cout << " ";
                }
                cout << k << ":" << v;
                first = false;
            }
            cout << "\n";
        }
    }
}
#endif

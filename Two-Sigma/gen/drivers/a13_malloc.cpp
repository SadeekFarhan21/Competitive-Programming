// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Allocator alloc(n);
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "MALLOC") {
            int size;
            cin >> size;
            cout << alloc.malloc(size) << "\n";
        } else if (cmd == "FREE") {
            int p;
            cin >> p;
            alloc.free(p);
        } else if (cmd == "WRITE") {
            int p, len, val;
            cin >> p >> len >> val;
            for (int i = 0; i < len; i++) {
                alloc.at(p + i) = val;
            }
        } else if (cmd == "CHECK") {
            int p, len, val;
            cin >> p >> len >> val;
            bool ok = true;
            for (int i = 0; i < len; i++) {
                if (alloc.at(p + i) != val) {
                    ok = false;
                }
            }
            cout << (ok ? "OK" : "CORRUPT") << "\n";
        }
    }
}
#endif

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    TopKEvents events(k);
    string cmd;
    while (cin >> cmd) {
        if (cmd == "CONSUME") {
            string key;
            long long count;
            cin >> key >> count;
            events.consume(key, count);
        } else if (cmd == "TOP") {
            vector<string> top = events.getTopK();
            if (top.empty()) {
                cout << "EMPTY\n";
            } else {
                for (int i = 0; i < (int)top.size(); i++) {
                    if (i > 0) {
                        cout << " ";
                    }
                    cout << top[i];
                }
                cout << "\n";
            }
        }
    }
}
#endif

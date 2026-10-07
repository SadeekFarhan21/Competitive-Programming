// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Codec codec;
    string lastInput, lastBits;
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "ENCODE" || cmd == "ENCODEB") {
            string s;
            if (cmd == "ENCODE") {
                cin >> s;
            } else {
                int n;
                cin >> n;
                for (int i = 0; i < n; i++) {
                    int b;
                    cin >> b;
                    s += (char)b;
                }
            }
            lastInput = s;
            lastBits = codec.encode(s);
            bool only01 = true;
            for (char c : lastBits) {
                if (c != '0' && c != '1') {
                    only01 = false;
                }
            }
            cout << lastBits.size() << " " << (only01 ? "OK" : "BAD") << "\n";
        } else if (cmd == "DECODE") {
            string back = codec.decode(lastBits);
            cout << (back == lastInput ? "MATCH" : "MISMATCH") << "\n";
        }
    }
}
#endif

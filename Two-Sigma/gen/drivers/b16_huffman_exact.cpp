// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    Huffman h;
    while (t--) {
        string s;
        cin >> s;
        string bits = h.encode(s);
        cout << bits << "\n";
        cout << (h.decode(bits) == s ? "MATCH" : "MISMATCH") << "\n";
    }
}
#endif

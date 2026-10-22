// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<string> tx(n);
        for (auto& s : tx) {
            cin >> s;
        }
        vector<string> res = groupTransactions(tx);
        cout << res.size() << "\n";
        for (const auto& s : res) {
            cout << s << "\n";
        }
    }
}
#endif

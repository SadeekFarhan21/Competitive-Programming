// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> prices(n);
        for (int& x : prices) {
            cin >> x;
        }
        vector<long long> res = windowDrawdown(prices, k);
        for (size_t i = 0; i < res.size(); i++) {
            cout << (i ? " " : "") << res[i];
        }
        cout << "\n";
    }
}
#endif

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
        vector<int> x(n), y(n);
        vector<string> names(n);
        for (int i = 0; i < n; i++) {
            cin >> names[i] >> x[i] >> y[i];
        }
        int q;
        cin >> q;
        vector<string> queries(q);
        for (auto& s : queries) {
            cin >> s;
        }
        for (const auto& r : nearestRook(x, y, names, queries)) {
            cout << r << "\n";
        }
    }
}
#endif

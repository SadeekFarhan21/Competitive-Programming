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
        vector<pair<int, int>> edges(n - 1);
        for (auto& [u, v] : edges) {
            cin >> u >> v;
        }
        cout << maxIndependentSet(n, edges) << "\n";
    }
}
#endif

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(n, vector<int>(m)), b(n, vector<int>(m));
        for (auto* g : {&a, &b}) {
            for (int i = 0; i < n; i++) {
                string row;
                cin >> row;
                for (int j = 0; j < m; j++) {
                    (*g)[i][j] = row[j] - '0';
                }
            }
        }
        cout << countMatchingRegions(a, b) << "\n";
    }
}
#endif

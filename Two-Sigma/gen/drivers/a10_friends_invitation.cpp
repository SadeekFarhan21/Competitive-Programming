// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int m;
        cin >> m;
        vector<pair<int, int>> conflicts(m);
        for (auto& [a, b] : conflicts) {
            cin >> a >> b;
        }
        cout << maxInvite(conflicts) << "\n";
    }
}
#endif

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
        vector<array<int, 3>> edges(m);
        for (auto& e : edges) {
            cin >> e[0] >> e[1] >> e[2];
        }
        cout << friendChain(edges) << "\n";
    }
}
#endif

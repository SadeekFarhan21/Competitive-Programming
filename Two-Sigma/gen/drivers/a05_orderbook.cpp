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
        vector<vector<int>> orders(n, vector<int>(3));
        for (auto& o : orders) {
            cin >> o[0] >> o[1] >> o[2];
        }
        cout << getNumberOfBacklogOrders(orders) << "\n";
    }
}
#endif

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, total;
        cin >> n >> total;
        vector<array<int, 4>> bids(n);
        for (auto& b : bids) {
            cin >> b[0] >> b[1] >> b[2] >> b[3];
        }
        vector<int> res = unallocatedBidders(bids, total);
        cout << res.size();
        for (int id : res) {
            cout << " " << id;
        }
        cout << "\n";
    }
}
#endif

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
        vector<int> parent(n), values(n);
        for (int& p : parent) {
            cin >> p;
        }
        for (int& v : values) {
            cin >> v;
        }
        cout << minPartitionDiff(parent, values) << "\n";
    }
}
#endif

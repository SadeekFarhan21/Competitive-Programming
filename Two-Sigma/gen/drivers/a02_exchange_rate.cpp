// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    cout << fixed << setprecision(6);
    while (t--) {
        int n;
        cin >> n;
        vector<string> names(n);
        for (auto& s : names) {
            cin >> s;
        }
        vector<vector<double>> rate(n, vector<double>(n));
        for (auto& row : rate) {
            for (double& x : row) {
                cin >> x;
            }
        }
        string src, dst;
        cin >> src >> dst;
        cout << bestRate(names, rate, src, dst) << "\n";
    }
}
#endif

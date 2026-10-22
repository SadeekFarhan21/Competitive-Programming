// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> xs(n), ys(n);
    for (int i = 0; i < n; i++) {
        cin >> xs[i] >> ys[i];
    }
    int q;
    cin >> q;
    vector<int> queries(q);
    for (int& x : queries) {
        cin >> x;
    }
    vector<double> ans = interpolate(xs, ys, queries);
    cout << fixed << setprecision(6);
    for (int i = 0; i < (int)ans.size(); i++) {
        if (i > 0) {
            cout << " ";
        }
        double v = ans[i];
        if (v > -5e-7 && v < 5e-7) {
            v = 0.0;  // never print -0.000000
        }
        cout << v;
    }
    cout << "\n";
}
#endif

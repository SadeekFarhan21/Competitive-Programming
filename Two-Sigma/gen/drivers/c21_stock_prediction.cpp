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
        vector<int> prices(n);
        for (int& p : prices) {
            cin >> p;
        }
        int q;
        cin >> q;
        vector<int> days(q);
        for (int& d : days) {
            cin >> d;
        }
        vector<int> ans = predictAnswers(prices, days);
        for (int i = 0; i < (int)ans.size(); i++) {
            if (i > 0) {
                cout << " ";
            }
            cout << ans[i];
        }
        cout << "\n";
    }
}
#endif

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
        string s;
        if (n > 0) {
            cin >> s;
        }
        cout << countInsertions(s) << "\n";
    }
}
#endif

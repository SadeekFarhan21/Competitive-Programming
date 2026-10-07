// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    for (int tc = 1; tc <= t; tc++) {
        int n;
        cin >> n;
        map<string, int> time;
        for (int i = 0; i < n; i++) {
            string name;
            int x;
            cin >> name >> x;
            time[name] = x;
        }
        int m;
        cin >> m;
        map<string, set<string>> deps;
        for (int i = 0; i < m; i++) {
            string name;
            int k;
            cin >> name >> k;
            set<string>& ds = deps[name];
            for (int j = 0; j < k; j++) {
                string d;
                cin >> d;
                ds.insert(d);
            }
        }
        vector<string> slices = buildSchedule(time, deps);
        cout << "Case #" << tc << ":\n";
        if (slices.empty() && n > 0) {
            cout << "CYCLE\n";
        }
        for (const string& s : slices) {
            // names inside a slice may come in any order: print them sorted
            vector<string> parts;
            stringstream ss(s);
            string part;
            while (getline(ss, part, ',')) {
                parts.push_back(part);
            }
            if (!parts.empty()) {
                sort(parts.begin() + 1, parts.end());
            }
            for (size_t i = 0; i < parts.size(); i++) {
                cout << (i ? "," : "") << parts[i];
            }
            cout << "\n";
        }
    }
}
#endif

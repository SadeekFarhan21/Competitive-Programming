// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    InMemoryDB db;
    string line;
    while (getline(cin, line)) {
        istringstream ss(line);
        vector<string> tokens;
        string tok;
        while (ss >> tok) {
            tokens.push_back(tok);
        }
        if (tokens.empty()) {
            continue;
        }
        vector<int> res = db.execute(tokens);
        if (tokens[0] == "SELECT") {
            if (res.empty()) {
                cout << "EMPTY\n";
            } else {
                for (int i = 0; i < (int)res.size(); i++) {
                    if (i > 0) {
                        cout << " ";
                    }
                    cout << res[i];
                }
                cout << "\n";
            }
        }
    }
}
#endif

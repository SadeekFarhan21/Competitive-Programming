// A06. Code Compilation (parallel build schedule as time slices)
//
// time[name] is how long a codebase takes to compile; deps[name] is the set of
// codebases that must finish before it can start. Parallelism is unlimited, and the
// scheduler always runs every codebase whose dependencies are done. Return the build
// as a sequence of time slices "<duration>,<codebase1>,<codebase2>,...": during each
// slice exactly the listed codebases are compiling. A codebase that starts keeps
// building until it is done, so it can span several slices.
//
// Example: time = {A:1, B:3, C:2, D:2, E:4}, deps = {B:{A}, C:{A}, D:{B,C}, E:{A,C}}
//   -> ["1,A", "2,B,C", "1,B,E", "2,D,E", "1,E"]   (everything is done at t = 7)
//
// Rules the tests assume:
//   - A codebase starts at the latest finish among its dependencies (0 with none).
//   - A new slice begins whenever some codebase starts or finishes.
//   - The order of names inside a slice doesn't matter (the checker sorts them).
//   - Every codebase, including every dependency, is a key in `time`. Empty input -> {}.
//   - If the dependencies contain a cycle (including a self-dependency), return {}.
//
// Input:  T, then T test cases, each:
//           n, then n lines "name time",
//           m, then m lines "name k dep_1 ... dep_k" (the dependencies of name).
// Output: for each test case, "Case #i:" and then one line per slice, or the single
//         line "CYCLE" if buildSchedule returns {} for a non-empty input.
// Constraints: up to 1000 codebases and 5000 dependency edges per test case,
//              1 <= time <= 1e4, names are letters and digits.
#include <bits/stdc++.h>
using namespace std;

vector<string> buildSchedule(const map<string, int>& time, const map<string, set<string>>& deps) {
    // your code hero 
    return {};
}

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

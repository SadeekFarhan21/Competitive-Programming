// Reference solution for LC12. Spoilers.
#include <bits/stdc++.h>
using namespace std;

vector<tuple<int, int, string>> compileSchedule(const map<string, int>& time,
                                                const map<string, set<string>>& deps) {
    map<string, int> indeg;
    map<string, vector<string>> users;
    for (const auto& [name, t] : time) indeg[name] = 0;
    for (const auto& [name, ds] : deps) {
        for (const string& d : ds) {
            users[d].push_back(name);
            indeg[name]++;
        }
    }
    map<string, int> start;
    queue<string> q;
    for (const auto& [name, deg] : indeg) {
        if (deg == 0) q.push(name);
        start[name] = 0;
    }
    vector<tuple<int, int, string>> out;
    while (!q.empty()) {
        string u = q.front();
        q.pop();
        int finish = start[u] + time.at(u);
        out.push_back({start[u], finish, u});
        for (const string& v : users[u]) {
            start[v] = max(start[v], finish);
            if (--indeg[v] == 0) q.push(v);
        }
    }
    if (out.size() != indeg.size()) return {};
    sort(out.begin(), out.end(), [](const auto& a, const auto& b) {
        if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
        return get<2>(a) < get<2>(b);
    });
    return out;
}

void parallelCompile(const map<string, int>& time,
                     const map<string, set<string>>& deps) {
    auto sched = compileSchedule(time, deps);
    if (sched.empty() && !time.empty()) {
        cout << "cycle detected" << endl;
        return;
    }
    int total = 0;
    for (const auto& [s, f, name] : sched) {
        cout << "t=" << s << ": start " << name << " (done at " << f << ")" << endl;
        total = max(total, f);
    }
    cout << "all done at t=" << total << endl;
}

// Reference solution for A06 (Code Compilation). Spoilers.
//
// Key ideas:
//   1. Start times first, with Kahn's topological sort: a codebase starts at the latest
//      finish among its dependencies. When we take u off the queue, push its finish time
//      into each dependent v: start[v] = max(start[v], finish[u]).
//   2. If the queue empties before every codebase was processed, there is a cycle -> {}.
//   3. Then sweep the timeline. Every start and every finish is an "event time". Between
//      two consecutive event times the set of running codebases does not change, so each
//      gap is one slice: "<gap length>,<running names>".
//
// Complexity: O((n + m) log n) time with std::map, O(n + m) space (plus the output).
#include <bits/stdc++.h>
using namespace std;

vector<string> buildSchedule(const map<string, int>& time, const map<string, set<string>>& deps) {
    // --- 1) start times via Kahn's algorithm ---
    map<string, int> waitingOn;              // number of unfinished dependencies
    map<string, int> start;                  // earliest start time
    map<string, vector<string>> dependents;  // d -> codebases that need d
    for (const auto& [name, t] : time) {
        waitingOn[name] = 0;
        start[name] = 0;
    }
    for (const auto& [name, ds] : deps) {
        for (const string& d : ds) {
            dependents[d].push_back(name);
            waitingOn[name]++;
        }
    }

    queue<string> ready;
    for (const auto& [name, count] : waitingOn) {
        if (count == 0) ready.push(name);
    }
    size_t processed = 0;
    while (!ready.empty()) {
        string u = ready.front();
        ready.pop();
        processed++;
        int finish = start[u] + time.at(u);
        for (const string& v : dependents[u]) {
            start[v] = max(start[v], finish);  // v can't start before u is done
            if (--waitingOn[v] == 0) ready.push(v);
        }
    }
    if (processed != time.size()) return {};  // cycle

    // --- 2) sweep: event time -> who starts / who finishes then ---
    map<int, vector<string>> startsAt, finishesAt;
    set<int> eventTimes;
    for (const auto& [name, s] : start) {
        int f = s + time.at(name);
        startsAt[s].push_back(name);
        finishesAt[f].push_back(name);
        eventTimes.insert(s);
        eventTimes.insert(f);
    }

    vector<string> slices;
    set<string> running;
    for (auto it = eventTimes.begin(); it != eventTimes.end(); ++it) {
        int now = *it;
        for (const string& name : finishesAt[now]) running.erase(name);
        for (const string& name : startsAt[now]) running.insert(name);

        auto nextIt = next(it);
        if (nextIt == eventTimes.end() || running.empty()) continue;
        string slice = to_string(*nextIt - now);
        for (const string& name : running) slice += "," + name;
        slices.push_back(slice);
    }
    return slices;
}

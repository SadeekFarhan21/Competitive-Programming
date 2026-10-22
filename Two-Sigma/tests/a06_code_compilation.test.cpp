#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a06_code_compilation.cpp"
#undef int  // in case the solution uses #define int long long

using V = vector<string>;
using Deps = map<string, set<string>>;

// names inside a slice may come in any order
static V norm(const V& slices) {
    V out;
    for (const string& s : slices) {
        V parts;
        stringstream ss(s);
        string p;
        while (getline(ss, p, ',')) parts.push_back(p);
        if (!parts.empty()) sort(parts.begin() + 1, parts.end());
        string r;
        for (size_t i = 0; i < parts.size(); i++) r += (i ? "," : "") + parts[i];
        out.push_back(r);
    }
    return out;
}

// Bellman-Ford style relaxation for start times, then walk time unit by unit.
static V brute(const map<string, int>& time, const Deps& deps) {
    map<string, int> start;
    for (auto& [k, v] : time) start[k] = 0;
    int n = time.size();
    bool stable = false;
    for (int round = 0; round <= n + 1 && !stable; round++) {
        stable = true;
        for (auto& [k, ds] : deps) {
            int s = 0;
            for (auto& d : ds) s = max(s, start[d] + time.at(d));
            if (s != start[k]) start[k] = s, stable = false;
        }
    }
    if (!stable) return {};
    int end = 0;
    for (auto& [k, s] : start) end = max(end, s + time.at(k));
    V out;
    set<string> prev;
    int len = 0;
    for (int t = 0; t <= end; t++) {
        set<string> cur;
        for (auto& [k, s] : start)
            if (s <= t && t < s + time.at(k)) cur.insert(k);
        if (t > 0 && (cur != prev || t == end) && !prev.empty()) {
            string s = to_string(len);
            for (auto& k : prev) s += "," + k;
            out.push_back(s);
            len = 0;
        }
        prev = cur;
        len++;
    }
    return out;
}

int main() {
    CASE("prompt example");
    map<string, int> t = {{"A", 1}, {"B", 3}, {"C", 2}, {"D", 2}, {"E", 4}};
    Deps d = {{"B", {"A"}}, {"C", {"A"}}, {"D", {"B", "C"}}, {"E", {"A", "C"}}};
    CHECK_EQ(norm(buildSchedule(t, d)), V({"1,A", "2,B,C", "1,B,E", "2,D,E", "1,E"}));

    CASE("empty");
    CHECK_EQ(buildSchedule({}, {}), V{});

    CASE("single codebase");
    CHECK_EQ(norm(buildSchedule({{"a", 4}}, {})), V({"4,a"}));

    CASE("no dependencies: everyone starts at 0");
    CHECK_EQ(norm(buildSchedule({{"z", 5}, {"a", 2}, {"m", 1}}, {})), V({"1,a,m,z", "1,a,z", "3,z"}));

    CASE("same finish time -> one slice");
    CHECK_EQ(norm(buildSchedule({{"a", 3}, {"b", 3}}, {})), V({"3,a,b"}));

    CASE("chain");
    CHECK_EQ(norm(buildSchedule({{"a", 2}, {"b", 3}, {"c", 4}}, {{"b", {"a"}}, {"c", {"b"}}})), V({"2,a", "3,b", "4,c"}));

    CASE("waits for the slowest dependency");
    CHECK_EQ(norm(buildSchedule({{"fast", 1}, {"slow", 10}, {"x", 1}}, {{"x", {"fast", "slow"}}})),
             V({"1,fast,slow", "9,slow", "1,x"}));

    CASE("one finishes as another starts");
    CHECK_EQ(norm(buildSchedule({{"a", 1}, {"b", 1}, {"c", 5}, {"d", 1}}, {{"b", {"a"}}, {"c", {"a"}}, {"d", {"b", "c"}}})),
             V({"1,a", "1,b,c", "4,c", "1,d"}));

    CASE("key in deps with empty set");
    CHECK_EQ(norm(buildSchedule({{"a", 2}}, {{"a", {}}})), V({"2,a"}));

    CASE("cycles");
    CHECK_EQ(buildSchedule({{"a", 1}, {"b", 1}}, {{"a", {"b"}}, {"b", {"a"}}}), V{});
    CHECK_EQ(buildSchedule({{"a", 1}}, {{"a", {"a"}}}), V{});
    CHECK_EQ(buildSchedule({{"a", 1}, {"b", 1}, {"c", 1}, {"d", 1}}, {{"b", {"a"}}, {"c", {"b", "d"}}, {"d", {"c"}}}), V{});

    CASE("random, up to 9 codebases");
    mt19937 rng(12);
    for (int it = 0; it < 2000; it++) {
        int n = rng() % 9 + 1;
        vector<string> names;
        for (int i = 0; i < n; i++) names.push_back(string(1, 'a' + i) + to_string(rng() % 3));
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        map<string, int> tm;
        Deps dp;
        for (int i = 0; i < n; i++) tm[names[i]] = rng() % 6 + 1;
        for (int i = 1; i < n; i++)
            for (int j = 0; j < i; j++)
                if (rng() % 3 == 0) dp[names[order[i]]].insert(names[order[j]]);
        if (it % 5 == 0 && n >= 2) {
            int i = rng() % n, j = rng() % n;
            dp[names[order[min(i, j)]]].insert(names[order[max(i, j)]]);
        }
        V got = norm(buildSchedule(tm, dp)), exp = brute(tm, dp);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      time: " << th::str(tm) << "\n      deps: " << th::str(dp) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("1000 codebases, ~5000 edges", 1000) {
        int n = 1000;
        map<string, int> tm;
        Deps dp;
        vector<string> names(n);
        for (int i = 0; i < n; i++) names[i] = "n" + to_string(i), tm[names[i]] = rng() % 100 + 1;
        for (int i = 1; i < n; i++)
            for (int k = 0; k < 5; k++) dp[names[i]].insert(names[rng() % i]);
        CHECK(!buildSchedule(tm, dp).empty());
    }

    return th::summary();
}

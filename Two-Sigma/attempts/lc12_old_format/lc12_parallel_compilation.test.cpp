#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "lc12_parallel_compilation.cpp"
#undef int  // in case the solution uses #define int long long

using Sched = vector<tuple<int, int, string>>;
using Deps = map<string, set<string>>;

static bool hasCycle(const string& u, const Deps& deps, map<string, int>& color) {
    color[u] = 1;
    auto it = deps.find(u);
    if (it != deps.end()) {
        for (auto& d : it->second) {
            if (color[d] == 1) return true;
            if (color[d] == 0 && hasCycle(d, deps, color)) return true;
        }
    }
    color[u] = 2;
    return false;
}

static Sched brute(const map<string, int>& time, const Deps& deps) {
    map<string, int> color;
    for (auto& [k, v] : time) {
        if (color[k] == 0 && hasCycle(k, deps, color)) return {};
    }
    map<string, int> start;
    for (auto& [k, v] : time) start[k] = 0;
    int n = time.size();
    for (int round = 0; round <= n + 1; round++) {
        bool changed = false;
        for (auto& [k, ds] : deps) {
            int s = 0;
            for (auto& d : ds) s = max(s, start[d] + time.at(d));
            if (s != start[k]) {
                start[k] = s;
                changed = true;
            }
        }
        if (!changed) {
            Sched out;
            for (auto& [k, s] : start) out.push_back({s, s + time.at(k), k});
            sort(out.begin(), out.end(), [](const auto& a, const auto& b) {
                if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
                return get<2>(a) < get<2>(b);
            });
            return out;
        }
        if (round == n + 1) return {};
    }
    return {};
}

int main() {
    CASE("prompt example");
    map<string, int> t = {{"A", 1}, {"B", 3}, {"C", 2}, {"D", 2}, {"E", 4}};
    Deps d = {{"B", {"A"}}, {"C", {"A"}}, {"D", {"B", "C"}}, {"E", {"A", "C"}}};
    CHECK_EQ(compileSchedule(t, d),
             Sched({{0, 1, "A"}, {1, 4, "B"}, {1, 3, "C"}, {3, 7, "E"}, {4, 6, "D"}}));

    CASE("empty");
    CHECK_EQ(compileSchedule({}, {}), Sched{});

    CASE("no dependencies");
    CHECK_EQ(compileSchedule({{"z", 5}, {"a", 2}, {"m", 1}}, {}),
             Sched({{0, 2, "a"}, {0, 1, "m"}, {0, 5, "z"}}));

    CASE("chain");
    CHECK_EQ(compileSchedule({{"a", 2}, {"b", 3}, {"c", 4}}, {{"b", {"a"}}, {"c", {"b"}}}),
             Sched({{0, 2, "a"}, {2, 5, "b"}, {5, 9, "c"}}));

    CASE("two dependencies with different times");
    CHECK_EQ(compileSchedule({{"fast", 1}, {"slow", 10}, {"x", 1}}, {{"x", {"fast", "slow"}}}),
             Sched({{0, 1, "fast"}, {0, 10, "slow"}, {10, 11, "x"}}));

    CASE("diamond");
    CHECK_EQ(compileSchedule({{"a", 1}, {"b", 1}, {"c", 5}, {"d", 1}}, {{"b", {"a"}}, {"c", {"a"}}, {"d", {"b", "c"}}}),
             Sched({{0, 1, "a"}, {1, 2, "b"}, {1, 6, "c"}, {6, 7, "d"}}));

    CASE("zero-time node");
    CHECK_EQ(compileSchedule({{"a", 0}, {"b", 3}}, {{"b", {"a"}}}), Sched({{0, 0, "a"}, {0, 3, "b"}}));

    CASE("key in deps with empty set");
    CHECK_EQ(compileSchedule({{"a", 2}}, {{"a", {}}}), Sched({{0, 2, "a"}}));

    CASE("cycles");
    CHECK_EQ(compileSchedule({{"a", 1}, {"b", 1}}, {{"a", {"b"}}, {"b", {"a"}}}), Sched{});
    CHECK_EQ(compileSchedule({{"a", 1}}, {{"a", {"a"}}}), Sched{});
    CHECK_EQ(compileSchedule({{"a", 1}, {"b", 1}, {"c", 1}, {"d", 1}},
                             {{"b", {"a"}}, {"c", {"b", "d"}}, {"d", {"c"}}}),
             Sched{});

    CASE("random, up to 9 codebases");
    mt19937 rng(12);
    for (int it = 0; it < 1500; it++) {
        int n = rng() % 9 + 1;
        vector<string> names;
        for (int i = 0; i < n; i++) names.push_back(string(1, 'a' + i) + to_string(rng() % 3));
        sort(names.begin(), names.end());
        names.erase(unique(names.begin(), names.end()), names.end());
        n = names.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        map<string, int> tm;
        Deps dp;
        for (int i = 0; i < n; i++) tm[names[i]] = rng() % 6;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (rng() % 3 == 0) dp[names[order[i]]].insert(names[order[j]]);
            }
        }
        if (it % 5 == 0 && n >= 2) {
            int i = rng() % n, j = rng() % n;
            dp[names[order[min(i, j)]]].insert(names[order[max(i, j)]]);
        }
        auto got = compileSchedule(tm, dp);
        auto exp = brute(tm, dp);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      time: " << th::str(tm) << "\n      deps: " << th::str(dp) << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("20000 codebases, ~100000 edges", 1500) {
        int n = 20000;
        map<string, int> tm;
        Deps dp;
        vector<string> names(n);
        for (int i = 0; i < n; i++) {
            names[i] = "n" + to_string(i);
            tm[names[i]] = rng() % 100;
        }
        for (int i = 1; i < n; i++) {
            for (int k = 0; k < 5; k++) dp[names[i]].insert(names[rng() % i]);
        }
        auto r = compileSchedule(tm, dp);
        CHECK_EQ((int)r.size(), n);
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a02_exchange_rate.cpp"
#undef int  // in case the solution uses #define int long long

static double brute(const vector<vector<double>>& r, int s, int d) {
    int n = r.size();
    if (s == d) return 1.0;
    vector<vector<double>> dp(1 << n, vector<double>(n, -1.0));
    dp[1 << s][s] = 1.0;
    double best = -1.0;
    for (int mask = 0; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (dp[mask][u] < 0) continue;
            if (u == d) { best = max(best, dp[mask][u]); continue; }
            for (int v = 0; v < n; v++) {
                if ((mask >> v) & 1 || r[u][v] <= 0) continue;
                double& t = dp[mask | (1 << v)][v];
                t = max(t, dp[mask][u] * r[u][v]);
            }
        }
    }
    return best;
}

int main() {
    vector<string> names = {"USD", "CAD", "EUR", "CNY"};
    vector<vector<double>> rate = {
        {1, 1.3, 1, 6.49}, {0.72, 1, 0.9, 5.5}, {1.1, 1.1, 1, 7.3}, {0.18, 0.2, 0.136, 1}};

    CASE("prompt example");
    CHECK_NEAR(bestRate(names, rate, "USD", "CNY"), 1.3 * 0.9 * 7.3, 1e-9);

    CASE("prompt table, other pairs");
    CHECK_NEAR(bestRate(names, rate, "CNY", "USD"), 0.2 * 0.9 * 1.1, 1e-9);     // CNY->CAD->EUR->USD 0.198
    CHECK_NEAR(bestRate(names, rate, "EUR", "CAD"), 7.3 * 0.18 * 1.3, 1e-9);    // EUR->CNY->USD->CAD 1.7082
    CHECK_NEAR(bestRate(names, rate, "CAD", "USD"), 0.9 * 7.3 * 0.18, 1e-9);    // CAD->EUR->CNY->USD 1.1826

    CASE("src == dst");
    CHECK_NEAR(bestRate(names, rate, "EUR", "EUR"), 1.0, 1e-12);

    CASE("unknown currency");
    CHECK_NEAR(bestRate(names, rate, "USD", "JPY"), -1.0, 1e-12);
    CHECK_NEAR(bestRate(names, rate, "GBP", "USD"), -1.0, 1e-12);

    CASE("table with zero rates");
    {
        vector<string> nm = {"A", "B", "C"};
        vector<vector<double>> r = {{1, 2, 0}, {0, 1, 0}, {5, 0, 1}};
        CHECK_NEAR(bestRate(nm, r, "A", "C"), -1.0, 1e-12);
        CHECK_NEAR(bestRate(nm, r, "C", "B"), 10.0, 1e-9);
    }

    CASE("table where A<->B rates are both 2");
    {
        // A->B 2, B->A 2, B->C 1, A->C 0.5
        vector<string> nm = {"A", "B", "C"};
        vector<vector<double>> r = {{1, 2, 0.5}, {2, 1, 1}, {0, 0, 1}};
        CHECK_NEAR(bestRate(nm, r, "A", "C"), 2.0, 1e-9);
    }

    CASE("direct rate 1.0 and a 4-hop chain of 1.1 rates");
    {
        vector<string> nm = {"A", "B", "C", "D", "E"};
        vector<vector<double>> r(5, vector<double>(5, 0));
        r[0][4] = 1.0;
        r[0][1] = 1.1; r[1][2] = 1.1; r[2][3] = 1.1; r[3][4] = 1.1;
        CHECK_NEAR(bestRate(nm, r, "A", "E"), 1.1 * 1.1 * 1.1 * 1.1, 1e-9);
    }

    CASE("all off-diagonal rates below 1");
    {
        vector<string> nm = {"A", "B", "C"};
        vector<vector<double>> r = {{1, 0.5, 0.9}, {0.5, 1, 0.5}, {0.5, 0.5, 1}};
        CHECK_NEAR(bestRate(nm, r, "A", "C"), 0.9, 1e-9);
    }

    CASE("single currency");
    CHECK_NEAR(bestRate({"X"}, {{1}}, "X", "X"), 1.0, 1e-12);

    CASE("random tables, n <= 7");
    mt19937 rng(3);
    for (int it = 0; it < 1500; it++) {
        int n = rng() % 7 + 1;
        vector<string> nm(n);
        for (int i = 0; i < n; i++) nm[i] = "C" + to_string(i);
        vector<vector<double>> r(n, vector<double>(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                if (i == j) r[i][j] = 1;
                else if (rng() % 4) r[i][j] = 0.5 + (rng() % 1000) / 1000.0;  // 0.5..1.5
            }
        int s = rng() % n, d = rng() % n;
        double exp = brute(r, s, d), got = bestRate(nm, r, nm[s], nm[d]);
        if (fabs(got - exp) > 1e-9 * max(1.0, fabs(exp))) {
            CHECK_NEAR(bestRate(nm, r, nm[s], nm[d]), exp, 1e-9);
            cout << "      n=" << n << " src=" << s << " dst=" << d << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("n = 10, every rate available", 3000) {
        int n = 10;
        vector<string> nm(n);
        for (int i = 0; i < n; i++) nm[i] = "C" + to_string(i);
        vector<vector<double>> r(n, vector<double>(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) r[i][j] = (i == j) ? 1 : 0.8 + (rng() % 1000) / 2000.0;
        CHECK_NEAR(bestRate(nm, r, nm[0], nm[n - 1]), brute(r, 0, n - 1), 1e-9);
    }

    return th::summary();
}

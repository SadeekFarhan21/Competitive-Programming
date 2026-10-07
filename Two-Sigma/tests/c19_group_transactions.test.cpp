#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c19_group_transactions.cpp"
#undef int  // in case the solution uses #define int long long

static vector<string> brute(const vector<string>& t) {
    map<string, int> cnt;
    for (auto& s : t) cnt[s]++;
    vector<pair<string, int>> v(cnt.begin(), cnt.end());  // already name-ascending
    stable_sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });
    vector<string> out;
    for (auto& [s, c] : v) out.push_back(s + " " + to_string(c));
    return out;
}

using VS = vector<string>;

int main() {
    CASE("prompt example");
    CHECK_EQ(groupTransactions({"notebook", "notebook", "mouse", "keyboard", "mouse"}),
             (VS{"mouse 2", "notebook 2", "keyboard 1"}));

    CASE("empty");
    CHECK_EQ(groupTransactions({}), VS{});

    CASE("single");
    CHECK_EQ(groupTransactions({"pen"}), (VS{"pen 1"}));

    CASE("all same");
    CHECK_EQ(groupTransactions({"a", "a", "a"}), (VS{"a 3"}));

    CASE("all distinct");
    CHECK_EQ(groupTransactions({"c", "a", "b"}), (VS{"a 1", "b 1", "c 1"}));

    CASE("higher count has later name");
    CHECK_EQ(groupTransactions({"z", "z", "a"}), (VS{"z 2", "a 1"}));

    CASE("one name is a prefix of another");
    CHECK_EQ(groupTransactions({"apple", "app", "apple", "app"}), (VS{"app 2", "apple 2"}));

    CASE("mixed upper and lower case");
    CHECK_EQ(groupTransactions({"b", "B", "a"}), (VS{"B 1", "a 1", "b 1"}));

    CASE("counts 10 and 2");
    {
        VS t(10, "x");
        t.push_back("y"); t.push_back("y");
        CHECK_EQ(groupTransactions(t), (VS{"x 10", "y 2"}));
    }

    CASE("names containing spaces");
    CHECK_EQ(groupTransactions({"usb cable", "usb cable", "hub"}), (VS{"usb cable 2", "hub 1"}));

    CASE("random inputs");
    mt19937 rng(6);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 25;
        VS t(n);
        for (auto& s : t) {
            int len = rng() % 3 + 1;
            s.clear();
            for (int i = 0; i < len; i++) s += char('a' + rng() % 3);
        }
        auto exp = brute(t);
        if (groupTransactions(t) != exp) {
            CHECK_EQ(groupTransactions(t), exp);
            cout << "      input: " << th::str(t) << "\n";
            break;
        }
        CHECK(true);
    }

    {
        VS t(500000);
        for (auto& s : t) s = "item" + to_string(rng() % 50000);
        auto exp = brute(t);
        TIMED("5e5 transactions, 5e4 distinct", 2000) {
            CHECK_EQ(groupTransactions(t), exp);
        }
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c26_correct_brackets.cpp"
#undef int  // in case the solution uses #define int long long

static bool valid(const string& t) {
    int b = 0;
    for (char c : t) {
        b += (c == '(') ? 1 : -1;
        if (b < 0) return false;
    }
    return b == 0;
}

static int brute(const string& s) {
    int cnt = 0;
    for (size_t p = 0; p <= s.size(); p++) {
        for (char c : {'(', ')'}) {
            string t = s.substr(0, p) + c + s.substr(p);
            if (valid(t)) cnt++;
        }
    }
    return cnt;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(countInsertions("(())"), 0);

    CASE("empty string");
    CHECK_EQ(countInsertions(""), 0);

    CASE("single char");
    CHECK_EQ(countInsertions("("), 1);   // "()" only by appending ')'
    CHECK_EQ(countInsertions(")"), 1);   // "()" only by prepending '('

    CASE("one more '(' than ')'");
    CHECK_EQ(countInsertions("(()"), 3);   // p=1 "()()", p=2 and p=3 "(())"
    CHECK_EQ(countInsertions("(("), 0);
    CHECK_EQ(countInsertions("()("), 1);

    CASE("one more ')' than '('");
    CHECK_EQ(countInsertions("())"), 3);   // p=0,1 "(())", p=2 "()()"
    CHECK_EQ(countInsertions(")("), 0);
    CHECK_EQ(countInsertions("))"), 0);
    CHECK_EQ(countInsertions("()))"), 0);

    CASE("unbalanced by 3");
    CHECK_EQ(countInsertions("((("), 0);
    CHECK_EQ(countInsertions(")))"), 0);

    CASE("strings starting with ')'");
    CHECK_EQ(countInsertions(")()"), 1);
    CHECK_EQ(countInsertions("()())"), 5);

    CASE("assorted short strings");
    for (string s : {"(()", "())", "()(", ")()", "(()()", "()())()", "((())", "(()))", ")(()"}) {
        CHECK_EQ(countInsertions(s), brute(s));
    }

    CASE("random strings, n <= 13");
    mt19937 rng(2);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 14;
        string s(n, '(');
        for (char& c : s) c = (rng() % 2) ? '(' : ')';
        int exp = brute(s);
        if (countInsertions(s) != exp) {
            CHECK_EQ(countInsertions(s), exp);
            cout << "      input: " << th::str(s) << "\n";
            break;
        }
        CHECK(true);
    }

    CASE("random strings one char away from valid");
    for (int it = 0; it < 5000; it++) {
        int k = rng() % 8 + 1;
        string s;
        // build a valid sequence then delete one char
        int open = 0;
        for (int i = 0; i < 2 * k; i++) {
            bool canOpen = open < 2 * k - i - open;  // keep room to close
            if (open == 0 || (canOpen && rng() % 2)) { s += '('; open++; }
            else { s += ')'; open--; }
        }
        // fix: ensure valid (close remaining)
        while (open-- > 0) s += ')';
        s.erase(s.begin() + rng() % s.size());
        int exp = brute(s);
        if (countInsertions(s) != exp) {
            CHECK_EQ(countInsertions(s), exp);
            cout << "      input: " << th::str(s) << "\n";
            break;
        }
        CHECK(true);
    }

    CASE("large: (^k )^(k-1)");
    {
        int k = 500000;
        string s = string(k, '(') + string(k - 1, ')');
        // ')' works at any p in [1, 2k-1] -> 2k-1 positions
        TIMED("n = 1e6", 1500) {
            CHECK_EQ(countInsertions(s), 2 * k - 1);
        }
    }

    return th::summary();
}

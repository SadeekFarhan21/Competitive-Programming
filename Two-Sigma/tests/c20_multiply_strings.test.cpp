#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c20_multiply_strings.cpp"
#undef int  // in case the solution uses #define int long long

static string i128(__int128 v) { return th::str(v); }

static string withZeros(long long v, int zeros, mt19937& rng) {
    string s = to_string(v < 0 ? -v : v);
    s = string(zeros, '0') + s;
    if (v < 0) s = "-" + s;
    return s;
}

int main() {
    CASE("prompt example");
    CHECK_EQ(multiplyStrings("-123", "456"), string("-56088"));

    CASE("small examples");
    CHECK_EQ(multiplyStrings("2", "3"), string("6"));
    CHECK_EQ(multiplyStrings("123", "456"), string("56088"));

    CASE("signs");
    CHECK_EQ(multiplyStrings("-123", "-456"), string("56088"));
    CHECK_EQ(multiplyStrings("123", "-456"), string("-56088"));
    CHECK_EQ(multiplyStrings("-1", "1"), string("-1"));

    CASE("zero operands");
    CHECK_EQ(multiplyStrings("0", "0"), string("0"));
    CHECK_EQ(multiplyStrings("0", "12345"), string("0"));
    CHECK_EQ(multiplyStrings("-0", "5"), string("0"));
    CHECK_EQ(multiplyStrings("-123", "0"), string("0"));
    CHECK_EQ(multiplyStrings("-000", "-0"), string("0"));

    CASE("leading zeros in input");
    CHECK_EQ(multiplyStrings("007", "006"), string("42"));
    CHECK_EQ(multiplyStrings("-0010", "0010"), string("-100"));
    CHECK_EQ(multiplyStrings("0001", "0001"), string("1"));

    CASE("all nines");
    CHECK_EQ(multiplyStrings("9", "9"), string("81"));
    CHECK_EQ(multiplyStrings("999", "999"), string("998001"));
    CHECK_EQ(multiplyStrings("99999999999", "1"), string("99999999999"));

    CASE("30-60 digit operands");
    CHECK_EQ(multiplyStrings("123456789012345678901234567890", "987654321098765432109876543210"),
             string("121932631137021795226185032733622923332237463801111263526900"));
    CHECK_EQ(multiplyStrings("-99999999999999999999999999", "99999999999999999999999999"),
             string("-9999999999999999999999999800000000000000000000000001"));
    CHECK_EQ(multiplyStrings("-31415926535897932384626433832795", "-27182818284590452353602874713527"),
             string("853973422267356706546355086954668447174445893592492906242717965"));
    CHECK_EQ(multiplyStrings("1" + string(60, '0'), "1" + string(45, '0')), "1" + string(105, '0'));

    CASE("random, up to 18 digits each");
    mt19937_64 rng(43);
    mt19937 rng32(43);
    for (int it = 0; it < 5000; it++) {
        int digits = rng() % 18 + 1;
        long long lim = 1;
        for (int i = 0; i < digits; i++) lim *= 10;
        long long a = (long long)(rng() % lim), b = (long long)(rng() % (lim));
        if (rng() % 2) a = -a;
        if (rng() % 2) b = -b;
        if (it % 50 == 0) a = 0;
        string sa = withZeros(a, rng() % 4 == 0 ? rng() % 3 : 0, rng32);
        string sb = withZeros(b, rng() % 4 == 0 ? rng() % 3 : 0, rng32);
        if (a == 0 && rng() % 2) sa = "-" + sa;
        string exp = i128((__int128)a * b);
        string got = multiplyStrings(sa, sb);
        if (got != exp) {
            CHECK_EQ(got, exp);
            cout << "      input: " << sa << " * " << sb << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("5000 digits x 5000 digits", 1500) {
        string a(5000, '0'), b(5000, '0');
        for (char& c : a) c = '0' + rng() % 10;
        for (char& c : b) c = '0' + rng() % 10;
        a[0] = '7';
        b[0] = '3';
        string r = multiplyStrings(a, b);
        CHECK(r.size() == 9999 || r.size() == 10000);
    }

    return th::summary();
}

#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "b16_huffman_exact.cpp"
#undef int  // in case the solution uses #define int long long

// Independent build: repeatedly sort a list of (freq, key, code-table) groups and
// merge the first two, prefixing '0' to the first group's codes and '1' to the second's.
static string brute(const string& s) {
    if (s.empty()) return "";
    map<char, long long> f;
    for (char c : s) f[c]++;
    struct G { long long freq; unsigned char key; map<char, string> codes; };
    vector<G> gs;
    for (auto [c, n] : f) gs.push_back({n, (unsigned char)c, {{c, ""}}});
    if (gs.size() == 1) return string(s.size(), '0');
    while (gs.size() > 1) {
        sort(gs.begin(), gs.end(), [](const G& a, const G& b) {
            return make_pair(a.freq, a.key) < make_pair(b.freq, b.key);
        });
        G x = gs[0], y = gs[1];
        G p{x.freq + y.freq, min(x.key, y.key), {}};
        for (auto& [c, cd] : x.codes) p.codes[c] = "0" + cd;
        for (auto& [c, cd] : y.codes) p.codes[c] = "1" + cd;
        gs.erase(gs.begin(), gs.begin() + 2);
        gs.push_back(p);
    }
    string out;
    for (char c : s) out += gs[0].codes[c];
    return out;
}

int main() {
    Huffman h;

    CASE("prompt example");
    CHECK_EQ(h.encode("aabbbc"), string("010111100"));
    CHECK_EQ(h.decode("010111100"), string("aabbbc"));

    CASE("empty string");
    CHECK_EQ(h.encode(""), string(""));
    CHECK_EQ(h.decode(""), string(""));

    CASE("one distinct character -> '0' each");
    CHECK_EQ(h.encode("zzzz"), string("0000"));
    CHECK_EQ(h.decode("0000"), string("zzzz"));
    CHECK_EQ(h.encode("x"), string("0"));
    CHECK_EQ(h.decode("0"), string("x"));

    CASE("two characters: the rarer one (or smaller on a tie) is '0'");
    CHECK_EQ(h.encode("ab"), string("01"));
    CHECK_EQ(h.encode("ba"), string("10"));
    CHECK_EQ(h.encode("abb"), string("011"));
    CHECK_EQ(h.encode("aab"), string("110"));

    CASE("all equal frequencies: ties broken by key");
    CHECK_EQ(h.encode("abcd"), string("00011011"));
    CHECK_EQ(h.decode("00011011"), string("abcd"));

    CASE("internal node key = smallest char in its subtree");
    // b:1 c:1 -> (2,b); a:2 vs (2,b): a wins the tie, so a = "0", {b,c} = "1x"
    CHECK_EQ(h.encode("aabc"), string("001011"));

    CASE("decode uses the most recent tree");
    h.encode("hello");
    string bits = h.encode("mississippi");
    CHECK_EQ(h.decode(bits), string("mississippi"));

    CASE("random vs brute force");
    mt19937 rng(909);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 30;
        int alpha = rng() % 8 + 1;
        string s;
        for (int i = 0; i < n; i++) s += (char)('a' + rng() % alpha);
        if (it % 4 == 0) for (char& c : s) c = (char)(33 + rng() % 94);
        string exp = brute(s), got = h.encode(s);
        if (got != exp || h.decode(got) != s) {
            CHECK_EQ(got, exp);
            CHECK_EQ(h.decode(got), s);
            cout << "      s: \"" << s << "\"\n";
            break;
        }
        CHECK(true);
    }

    TIMED("|s| = 1000000, 94 symbols", 1000) {
        string s(1000000, ' ');
        for (char& c : s) c = (char)(33 + min(93u, (unsigned)(rng() % 200) / 2));
        CHECK_EQ(h.decode(h.encode(s)), s);
    }

    return th::summary();
}

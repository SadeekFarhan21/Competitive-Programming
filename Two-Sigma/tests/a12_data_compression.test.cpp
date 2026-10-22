#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "a12_data_compression.cpp"
#undef int  // in case the solution uses #define int long long

// Minimum possible encoded length (reference computation).
static long long optimalBits(const string& s) {
    if (s.empty()) return 0;
    map<char, long long> f;
    for (char c : s) f[c]++;
    if (f.size() == 1) return (long long)s.size();
    priority_queue<long long, vector<long long>, greater<>> pq;
    for (const auto& [c, x] : f) pq.push(x);
    long long cost = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        cost += a + b;
        pq.push(a + b);
    }
    return cost;
}

static string show(const string& s) {
    if (s.size() > 60) return "<string of length " + to_string(s.size()) + ">";
    string r;
    for (unsigned char c : s) {
        if (c >= 32 && c < 127) r += (char)c;
        else r += "\\x" + string(1, "0123456789abcdef"[c >> 4]) + string(1, "0123456789abcdef"[c & 15]);
    }
    return "\"" + r + "\"";
}

// Runs encode then decode, checks all properties. Returns true if all good.
static bool roundTrip(Codec& c, const string& s) {
    string bits = c.encode(s);
    bool only01 = all_of(bits.begin(), bits.end(), [](char b) { return b == '0' || b == '1'; });
    long long opt = optimalBits(s);
    string back = c.decode(bits);
    bool ok = only01 && (long long)bits.size() == opt && back == s;
    if (!ok) {
        if (th::shown < th::MAX_SHOWN) cout << "      input: " << show(s) << "\n";
        CHECK(only01);
        CHECK_EQ((long long)bits.size(), opt);
        CHECK(back == s);
        if (back != s && th::shown < th::MAX_SHOWN) cout << "      decoded: " << show(back) << "\n";
    } else {
        CHECK(true);
    }
    return ok;
}

int main() {
    Codec c;

    CASE("empty string");
    CHECK_EQ(c.encode(""), string(""));
    CHECK_EQ(c.decode(""), string(""));

    CASE("single char / single distinct char -> 1 bit each");
    roundTrip(c, "a");
    roundTrip(c, "aaaaaaa");
    CHECK_EQ(c.encode("zzz").size(), (size_t)3);

    CASE("known costs");
    CHECK_EQ(optimalBits("aaabbc"), 9LL);  // sanity of the checker itself
    roundTrip(c, "aaabbc");                 // 9 bits
    roundTrip(c, "abcd");                   // 8 bits
    roundTrip(c, "ab");                     // 2 bits
    roundTrip(c, "aaaaaaaaab");             // 10 bits
    roundTrip(c, "abracadabra");
    roundTrip(c, "the quick brown fox jumps over the lazy dog");

    CASE("one very frequent char plus rare chars");
    {
        string s = string(1000, 'e') + string(10, 'x') + string(10, 'y') + "z";
        string bits = c.encode(s);
        CHECK_EQ((long long)bits.size(), optimalBits(s));
        CHECK(bits.size() < 2 * s.size());
        CHECK(c.decode(bits) == s);
    }

    CASE("unusual bytes: NUL, high bytes, whitespace");
    {
        string s;
        s += '\0'; s += '\0'; s += (char)200; s += (char)255; s += '\n'; s += ' '; s += (char)128; s += '\0';
        roundTrip(c, s);
        string all;
        for (int b = 0; b < 256; b++) all += (char)b;
        roundTrip(c, all);  // 256 equal freqs -> exactly 8 bits each
        CHECK_EQ(c.encode(all).size(), (size_t)2048);
    }

    CASE("alternating encode/decode with different alphabets");
    {
        Codec d;
        roundTrip(d, "aaaaabbbc");
        roundTrip(d, "xyzxyzxyzq");    // totally new alphabet
        roundTrip(d, "a");             // shrink to 1 symbol
        roundTrip(d, "ba");            // a must not keep its old code
        roundTrip(d, "");
        roundTrip(d, "hello world");
    }

    CASE("Fibonacci frequencies");
    {
        string s;
        long long a = 1, b = 1;
        for (int i = 0; i < 20; i++) {
            s += string(a, (char)('a' + i));
            long long t = a + b; a = b; b = t;
        }
        roundTrip(c, s);
    }

    CASE("random strings");
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 200;
        int alpha = rng() % 256 + 1;
        string s;
        for (int i = 0; i < n; i++) {
            int x;
            if (it % 2 == 0) {
                x = rng() % alpha;
            } else {
                x = 0;
                while (x + 1 < alpha && rng() % 3 == 0) x++;  // geometric -> skewed
            }
            s += (char)x;
        }
        if (!roundTrip(c, s)) break;
    }

    TIMED("1e6 chars encode + decode", 3000) {
        string s(1000000, 'a');
        for (char& ch : s) {
            int x = 0;
            while (x < 60 && rng() % 2 == 0) x++;
            ch = (char)('!' + x);
        }
        string bits = c.encode(s);
        CHECK_EQ((long long)bits.size(), optimalBits(s));
        CHECK(c.decode(bits) == s);
    }

    return th::summary();
}

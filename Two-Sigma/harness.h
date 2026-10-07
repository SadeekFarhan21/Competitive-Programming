// Minimal test harness shared by every tests/*.test.cpp file.
//
//   CHECK(cond)                 - boolean check
//   CHECK_EQ(actual, expected)  - equality; prints both sides on failure
//   CHECK_NEAR(actual, expected, eps)
//   CASE("name")                - labels the checks that follow
//   TIMED("name", ms) { ... }   - runs the block, fails if it takes longer than ms
//   return th::summary();       - at the end of main
#pragma once
#include <bits/stdc++.h>

namespace th {

inline int passed = 0, failed = 0, shown = 0;
inline std::string current = "(unnamed)";
constexpr int MAX_SHOWN = 15;

template <class T> std::string str(const T& v);

inline std::string str_impl(const std::string& s) { return "\"" + s + "\""; }
inline std::string str_impl(const char* s) { return str_impl(std::string(s)); }
inline std::string str_impl(char c) { return std::string("'") + c + "'"; }
inline std::string str_impl(bool b) { return b ? "true" : "false"; }
inline std::string str_impl(__int128 v) {
    if (v == 0) return "0";
    bool neg = v < 0;
    std::string s;
    while (v != 0) {
        int d = (int)(v % 10);
        if (d < 0) d = -d;
        s += char('0' + d);
        v /= 10;
    }
    if (neg) s += '-';
    std::reverse(s.begin(), s.end());
    return s;
}
template <class T>
auto str_impl(const T& v) -> decltype(std::declval<std::ostream&>() << v, std::string()) {
    std::ostringstream os;
    os << std::setprecision(12) << v;
    return os.str();
}
template <class A, class B> std::string str_impl(const std::pair<A, B>& p) {
    return "(" + str(p.first) + ", " + str(p.second) + ")";
}
template <class... Ts> std::string str_impl(const std::tuple<Ts...>& t) {
    std::string s = "(";
    std::apply([&](const auto&... xs) {
        int i = 0;
        ((s += (i++ ? ", " : "") + str(xs)), ...);
    }, t);
    return s + ")";
}
template <class T> std::string str_impl(const std::optional<T>& o) {
    return o ? "some(" + str(*o) + ")" : "nullopt";
}
template <class C>
auto str_impl(const C& c) -> decltype(c.begin(), c.end(), std::string()) {
    std::string s = "[";
    int i = 0;
    for (const auto& x : c) {
        if (i == 40) { s += ", ..."; break; }
        s += (i++ ? ", " : "") + str(x);
    }
    return s + "]";
}
template <class T> std::string str(const T& v) { return str_impl(v); }

inline void report(bool ok, const char* file, int line, const std::string& what) {
    if (ok) { ++passed; return; }
    ++failed;
    if (shown++ < MAX_SHOWN) {
        std::cout << "  FAIL [" << current << "] line " << line << ": " << what << "\n";
    }
}

inline int summary() {
    if (shown > MAX_SHOWN) std::cout << "  ... " << (shown - MAX_SHOWN) << " more failures hidden\n";
    std::cout << (failed == 0 ? "PASS" : "FAIL") << "  " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}

struct Timer {
    std::string name;
    double limit;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    int line;
    bool done = false;
    ~Timer() {
        double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        std::ostringstream os;
        os << "time limit: " << std::fixed << std::setprecision(1) << ms << " ms > " << limit << " ms";
        report(ms <= limit, __FILE__, line, os.str());
    }
};

}  // namespace th

#define CASE(name) (th::current = (name))
#define CHECK(cond) th::report(static_cast<bool>(cond), __FILE__, __LINE__, "CHECK(" #cond ")")
#define CHECK_EQ(actual, expected)                                                            \
    do {                                                                                      \
        auto&& th_a = (actual);                                                               \
        auto&& th_e = (expected);                                                             \
        bool th_ok = (th_a == th_e);                                                          \
        th::report(th_ok, __FILE__, __LINE__,                                                 \
                   th_ok ? "" : std::string(#actual) + "\n      got:      " + th::str(th_a) + \
                                    "\n      expected: " + th::str(th_e));                    \
    } while (0)
#define CHECK_NEAR(actual, expected, eps)                                                      \
    do {                                                                                       \
        double th_a = (actual), th_e = (expected);                                             \
        bool th_ok = std::fabs(th_a - th_e) <= (eps) * std::max(1.0, std::fabs(th_e));         \
        th::report(th_ok, __FILE__, __LINE__,                                                  \
                   th_ok ? "" : std::string(#actual) + "\n      got:      " + th::str(th_a) +  \
                                    "\n      expected: " + th::str(th_e));                     \
    } while (0)
// Usage: TIMED("big input", 1000) { ...work... }
#define TIMED(name, ms) \
    for (th::Timer th_t{(th::current = (name)), (double)(ms), std::chrono::steady_clock::now(), __LINE__}; !th_t.done; th_t.done = true)

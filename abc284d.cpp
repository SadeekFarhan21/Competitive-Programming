#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
#define int long long int
#define double long double
const int maxn = 3 * 1e6;
bitset<maxn> prime;
vector<int> primes;
int64_t isqrt(int64_t x) {
    int64_t r = sqrtl((int)x);

    while ((__int128)(r + 1) * (r + 1) <= x)
        ++r;
    while ((__int128)r * r > x)
        --r;

    return r;
}
void sieve() {
    prime.set();
    prime[0] = 0;
    prime[1] = 0;
    for (int i = 2; i < maxn; i += 1) {
        if (prime[i]) {
            primes.push_back(i);
            for (int j = i * i; j < maxn; j += i) {
                prime[j] = 0;
            }
        }
    }
}

void solve() {
    int n;
    cin >> n;
    for (size_t i = 0; i < primes.size(); i++) {
        if (n % primes[i] == 0) {
            n /= primes[i];
            if (n % primes[i] == 0) {
                cout << primes[i] << ' ' << n / primes[i] << '\n';
                return;
            } else {
                cout << isqrt(n) << " " << primes[i] << '\n';
                return;
            }
        }
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    sieve();
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        solve();
    }
    return 0;
}
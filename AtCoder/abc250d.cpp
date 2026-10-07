#include <bits/stdc++.h>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
#define int long long
#define double long double
#define dbg(x) cerr << #x << " = " << (x) << endl;

const int maxn = 1e6;
bitset<maxn + 1> is_prime;
vector<int> prefix;
vector<int> primes;

void sieve() {
    is_prime.set();
    prefix.resize(maxn);
    is_prime[0] = is_prime[1] = 0;
    for (size_t i = 2; i <= maxn; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (size_t j = i * i; j <= maxn; j += i) {
                is_prime[j] = 0;
            }
        }
    }

    for (int i = 1; i <= maxn; i++) {
        prefix[i] = prefix[i - 1] + is_prime[i];
    }
}

void solve() {
    int n;
    cin >> n;
    int answer = 0;
    for (int i = 0; i < primes.size(); i++) {
        if (primes[i] * primes[i] * primes[i] > n) {
            break;
        }
        int limit = min(primes[i] - 1, n / (primes[i] * primes[i] * primes[i]));
        answer += prefix[limit];
    }
    cout << answer << '\n';
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    sieve();
    solve();
    return 0;
}
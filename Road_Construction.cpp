#include <bits/stdc++.h>
using namespace std;
#define int long long

int number = 0, largest = 0;
struct DSU {
    vector<int> parent;
    vector<int> size;
    DSU(int n) {
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int a) {
        if (parent[a] == a) {
            return a;
        }
        return parent[a] = find(parent[a]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }
        number--;
        if (size[a] < size[b]) {
            swap(a, b);
        }
        size[a] += size[b];
        largest = max(largest, size[a]);
        parent[b] = a;
        return true;
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int n, m;
    cin >> n >> m;
    number = n, largest = 1;
    DSU graph(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        graph.unite(a, b);
        cout << number << " " << largest << "\n";
    }
}
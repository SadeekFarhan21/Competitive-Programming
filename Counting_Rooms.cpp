#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<pair<int, int>> directions = {
    {1, 0},
    {0, 1},
    {-1, 0},
    {0, -1}};

void dfs(int x, int y, int m, int n, vector<string> &grid, vector<vector<bool>> &visited) {
    visited[x][y] = true;
    for (int i = 0; i < 4; i++) {
        int new_x = x + directions[i].first;
        int new_y = y + directions[i].second;
        if (new_x >= 0 && new_x < n && new_y >= 0 && new_y < m && !visited[new_x][new_y] && grid[new_x][new_y] == '.') {
            dfs(new_x, new_y, m, n, grid, visited);
        }
    }
}
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }

    int count = 0;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!visited[i][j] && grid[i][j] == '.') {
                dfs(i, j, m, n, grid, visited);
                count += 1;
            }
        }
    }
    cout << count << "\n";
    return 0;
}
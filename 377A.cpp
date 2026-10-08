#include <bits/stdc++.h>
using namespace std;
const int dx[] = {0, 0, 1, -1};
const int dy[] = {1, -1, 0, 0};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int m, n, k;
    cin >> m >> n >> k;
    // taking the grid as input
    vector<string> grid(m);
    int cells = 0;
    for (int i = 0; i < m; i++) {
        cin >> grid[i];
        for (int j = 0; j < n; j++) {
            int val = grid[i][j] == '.';
            cells += val;
        }
    }

    // starting point
    pair<int, int> start;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '.') {
                start = {i, j};
                break;
            }
        }
    }

    // traversing the array
    queue<pair<int, int>> q;
    vector<vector<bool>> visited(m, vector<bool>(n, false));
    int count = 1;
    visited[start.first][start.second] = true;
    q.push(start);
    bool found = false;
    while (!q.empty() && count < cells - k) {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4 && count < cells - k; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '.' && !visited[nx][ny]) {
                visited[nx][ny] = true;
                q.push({nx, ny});
                count += 1;
            }
        }
    }

    // marking the new grid
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == '.' && !visited[i][j]) {
                grid[i][j] = 'X';
            }
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << grid[i][j];
        }
        cout << '\n';
    }
    return 0;
}
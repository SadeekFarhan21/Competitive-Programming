// Mock Robot for c28_vacuum_cleaner. Your code only sees the public move/clean
// API; the test inspects the grid and move counters afterwards.
#pragma once
#include <bits/stdc++.h>

class Robot {
public:
    Robot(std::vector<std::string> grid, int row, int col, long long callCap = 5000000)
        : g(std::move(grid)), r(row), c(col), cap(callCap) {}

    bool moveLeft() { return step(0, -1); }
    bool moveRight() { return step(0, 1); }
    bool moveUp() { return step(-1, 0); }
    bool moveDown() { return step(1, 0); }
    void clean() {
        tick();
        if (g[r][c] == '.') g[r][c] = 'C';
    }

    // For tests only.
    const std::vector<std::string>& grid() const { return g; }
    long long successfulMoves() const { return moves; }
    long long totalCalls() const { return calls; }

private:
    std::vector<std::string> g;
    int r, c;
    long long cap;
    long long moves = 0, calls = 0;

    void tick() {
        if (++calls > cap) throw std::runtime_error("robot call cap exceeded (infinite loop?)");
    }
    bool step(int dr, int dc) {
        tick();
        int nr = r + dr, nc = c + dc;
        if (nr < 0 || nr >= (int)g.size() || nc < 0 || nc >= (int)g[nr].size() || g[nr][nc] == 'X') {
            return false;
        }
        r = nr;
        c = nc;
        moves++;
        return true;
    }
};

// Grader used by the tests and the I/O driver: runs `run(robot)` on a copy of
// `grid` starting at (row, col) and returns "OK", "DIRTY k" (k reachable dirty
// cells left), "OVER BUDGET" (too many successful moves) or "LOOP" (call cap hit).
template <class F>
std::string checkRoom(const std::vector<std::string>& grid, int row, int col, F run) {
    int R = grid.size();
    std::vector<std::vector<char>> reach(R);
    for (int i = 0; i < R; i++) reach[i].assign(grid[i].size(), 0);
    std::vector<std::pair<int, int>> stack = {{row, col}};
    reach[row][col] = 1;
    long long count = 0;
    while (!stack.empty()) {
        auto [x, y] = stack.back();
        stack.pop_back();
        count++;
        const int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= R || ny < 0 || ny >= (int)grid[nx].size()) continue;
            if (grid[nx][ny] == 'X' || reach[nx][ny]) continue;
            reach[nx][ny] = 1;
            stack.push_back({nx, ny});
        }
    }
    Robot robot(grid, row, col, 200 * count + 1000);
    try {
        run(robot);
    } catch (const std::runtime_error&) {
        return "LOOP";
    }
    const auto& g = robot.grid();
    int dirty = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < (int)g[i].size(); j++) {
            if (reach[i][j] && g[i][j] == '.') dirty++;
        }
    }
    if (dirty > 0) return "DIRTY " + std::to_string(dirty);
    if (robot.successfulMoves() > 4 * count) return "OVER BUDGET";
    return "OK";
}

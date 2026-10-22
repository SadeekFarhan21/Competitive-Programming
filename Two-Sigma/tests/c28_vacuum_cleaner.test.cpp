#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "c28_vacuum_cleaner.cpp"
#undef int  // in case the solution uses #define int long long

struct Result {
    bool ok;
    string why;
};

static Result runRoom(const vector<string>& grid, int r, int c) {
    string v = checkRoom(grid, r, c, [](Robot& robot) {
        Solution s(robot);
        s.cleanHouse();
    });
    if (v == "OK") return {true, ""};
    return {false, v};
}

#define CHECK_ROOM(grid, r, c)                                          \
    do {                                                                \
        Result res = runRoom(grid, r, c);                               \
        CHECK_EQ(res.why, string(""));                                  \
    } while (0)

int main() {
    CASE("single cell");
    CHECK_ROOM(vector<string>({"."}), 0, 0);
    CHECK_ROOM(vector<string>({"C"}), 0, 0);

    CASE("open room, start in middle");
    CHECK_ROOM(vector<string>({".....", ".....", "....."}), 1, 2);

    CASE("start in a corner");
    CHECK_ROOM(vector<string>({"....", "....", "...."}), 2, 3);

    CASE("walls and already clean cells");
    CHECK_ROOM(vector<string>({
                   "..X..",
                   ".XX.C",
                   "...X.",
                   "XC...",
               }),
               0, 0);

    CASE("corridor / spiral");
    CHECK_ROOM(vector<string>({
                   ".........",
                   "XXXXXXXX.",
                   "........X",
                   ".XXXXXX..",
                   "......X.X",
               }),
               4, 0);

    CASE("dirt in a walled-off area");
    CHECK_ROOM(vector<string>({
                   "..X..",
                   "..X..",
                   "XXX..",
               }),
               0, 0);

    CASE("1-wide rows and columns");
    CHECK_ROOM(vector<string>({".........."}), 0, 5);
    CHECK_ROOM(vector<string>({".", ".", ".", ".", "."}), 2, 0);

    CASE("start surrounded by walls");
    CHECK_ROOM(vector<string>({"X.X", "X.X", "XXX"}), 1, 1);

    CASE("random rooms up to 10 x 10");
    mt19937 rng(489);
    for (int it = 0; it < 1500; it++) {
        int R = rng() % 10 + 1, C = rng() % 10 + 1;
        int wallPct = rng() % 45;
        vector<string> g(R, string(C, '.'));
        for (auto& row : g) {
            for (char& ch : row) {
                int x = rng() % 100;
                if (x < wallPct) {
                    ch = 'X';
                } else if (x < wallPct + 10) {
                    ch = 'C';
                }
            }
        }
        int r = rng() % R, c = rng() % C;
        if (g[r][c] == 'X') g[r][c] = '.';
        Result res = runRoom(g, r, c);
        if (!res.ok) {
            CHECK_EQ(res.why, string(""));
            cout << "      start: (" << r << "," << c << ")\n";
            for (auto& row : g) cout << "        " << row << "\n";
            break;
        }
        CHECK(true);
    }

    TIMED("120 x 120 open room", 3000) {
        vector<string> g(120, string(120, '.'));
        for (int i = 0; i < 2000; i++) g[rng() % 120][rng() % 120] = 'X';
        g[60][60] = '.';
        CHECK_ROOM(g, 60, 60);
    }

    return th::summary();
}

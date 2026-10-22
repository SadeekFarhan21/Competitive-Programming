// Reference solution for C28 (Vacuum Cleaner / "robot room cleaner"). Spoilers.
//
// Key ideas:
//   1. We don't know where we are, so invent coordinates: the start is (0, 0).
//   2. DFS: clean the current cell, then try each of the 4 directions. If the move
//      succeeds, recurse there, then BACKTRACK by moving the opposite way so the robot
//      is physically back where this call expects it.
//   3. Remember every cell we have visited AND every wall we have bumped into, so we
//      never step or bump twice. Each tree edge costs 2 moves (there and back), which
//      keeps us well under the 4 * cells budget.
//
// Complexity: O(cells) robot calls and time (times log for the set), O(cells) space.
#include <bits/stdc++.h>
#include "../vacuum_robot.h"
using namespace std;

class Solution {
    Robot& robot;
    set<pair<int, int>> known;  // visited cells and walls, in our invented coordinates

    // Direction d: 0 = up, 1 = right, 2 = down, 3 = left. Opposite of d is (d + 2) % 4.
    static constexpr int dRow[4] = {-1, 0, 1, 0};
    static constexpr int dCol[4] = {0, 1, 0, -1};

    bool move(int d) {
        switch (d) {
            case 0: return robot.moveUp();
            case 1: return robot.moveRight();
            case 2: return robot.moveDown();
            default: return robot.moveLeft();
        }
    }

    void explore(int row, int col) {
        known.insert({row, col});
        robot.clean();
        for (int d = 0; d < 4; d++) {
            int nextRow = row + dRow[d], nextCol = col + dCol[d];
            if (known.count({nextRow, nextCol})) continue;
            if (move(d)) {
                explore(nextRow, nextCol);
                move((d + 2) % 4);  // come back so we're at (row, col) again
            } else {
                known.insert({nextRow, nextCol});  // wall: never try it again
            }
        }
    }

public:
    Solution(Robot& r) : robot(r) {}

    void cleanHouse() {
        explore(0, 0);
    }
};

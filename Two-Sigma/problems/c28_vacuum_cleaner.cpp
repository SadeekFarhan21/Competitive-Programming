// C28. Vacuum Cleaner
//
// A robot starts at an unknown position in a room of unknown size
// ('X' wall, '.' dirt, 'C' clean). You can only use the Robot API
// (see vacuum_robot.h):
//   bool moveLeft(), moveRight(), moveUp(), moveDown()  -- true if the robot moved
//   void clean()                                        -- cleans the current cell
// Write cleanHouse() so that every dirty cell reachable from the start is cleaned.
//
// Rules:
//   - Moves are absolute (no facing direction): up = row-1, right = col+1.
//   - Leaving the room is like hitting a wall (the move returns false).
//   - Every reachable '.' must end as 'C'.
//   - Successful moves must not exceed 4 * (number of reachable cells).
//
// Input:  T, then T rooms, each: "R C r c" (size and 0-indexed start), then R rows.
// Output: one verdict per room, produced by the mock robot:
//           OK, DIRTY k (k reachable dirty cells left), OVER BUDGET, or LOOP
//           (far too many robot calls). Every expected answer is OK.
// Constraints: 1 <= R, C <= 120; the start is not a wall.
#include "../vacuum_robot.h"
#include <bits/stdc++.h>
using namespace std;

class Solution {
    Robot &robot;

  public:
    Solution(Robot &r) : robot(r) {}

    void cleanHouse() {
        // your code here
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    int t;
    cin >> t;
    while (t--) {
        int R, C, r, c;
        cin >> R >> C >> r >> c;
        vector<string> grid(R);
        for (auto &row : grid) {
            cin >> row;
        }
        cout << checkRoom(grid, r, c, [](Robot &robot) {
            Solution s(robot);
            s.cleanHouse();
        }) << "\n";
    }
}
#endif

# C28. Vacuum Cleaner

## Statement

A cleaning robot is placed somewhere in an office. It has no map: it does not know the size of the room, where the walls are, or where it stands. It can only try to move one step in a direction and report whether the move worked, and clean the cell it is on. Write the robot's control program.

The room is a grid of $R$ rows and $C$ columns. Each cell is a wall `X`, a dirty floor cell `.`, or a clean floor cell `C`. The robot starts on a floor cell. A floor cell is **reachable** if the robot can get to it from the start by moving up, down, left and right through floor cells. The start cell itself is reachable.

Your program controls the robot only through this API:

```
class Robot {
public:
    bool moveLeft();   // column - 1
    bool moveRight();  // column + 1
    bool moveUp();     // row - 1
    bool moveDown();   // row + 1
    void clean();      // cleans the current cell
};
```

- Directions are absolute; the robot has no facing direction. Up decreases the row index and right increases the column index.
- A move succeeds and returns `true` if the target cell is a floor cell. If the target is a wall, or lies outside the room, the robot stays where it is and the call returns `false`.
- `clean()` turns the current cell into `C` if it is dirty, and does nothing otherwise.

Implement `cleanHouse()` in the class below. It must use only the `Robot` API.

```
class Solution {
    Robot &robot;
public:
    Solution(Robot &r) : robot(r) {}
    void cleanHouse();
};
```

Let $N$ be the number of reachable cells. Your program must satisfy all of these:

- When `cleanHouse()` returns, every reachable cell is clean.
- The number of **successful** moves is at most $4N$. Failed moves do not count toward this budget.
- The total number of calls to the robot (all four moves, successful or not, plus `clean()`) is at most $200N + 1000$. When this limit is exceeded the run is stopped.

The robot may finish at any cell.

## Input

The first line contains a single integer $T$, the number of rooms.

Each room starts with a line containing four integers $R$, $C$, $r$ and $c$: the size of the room and the start cell (row $r$, column $c$, both $0$-indexed). Each of the next $R$ lines contains a string of length $C$ made of `X`, `.` and `C`: a row of the room.

The room is given only to the grader. Your program cannot see it.

## Output

For each room, the grader prints one verdict:

- `OK` if every rule above holds;
- `DIRTY k` if $k \ge 1$ reachable cells are still dirty;
- `OVER BUDGET` if all reachable cells are clean but there were more than $4N$ successful moves;
- `LOOP` if the robot was called more than $200N + 1000$ times.

A correct program prints `OK` for every room.

## Constraints

- $1 \le T$
- $1 \le R, C \le 120$
- $0 \le r < R$, $0 \le c < C$, and the start cell is not a wall.

## Examples

```input
2
3 5 0 0
..X..
.CX..
..XX.
1 1 0 0
.
```

## Note

In the first room the robot starts in the top-left corner. The column of walls cuts the room in two. The reachable cells are the six cells of columns $0$ and $1$ ($N = 6$); one of them is already clean. The five dirty cells on the right of the walls are not reachable, so they may stay dirty. The robot must clean the five reachable dirty cells using at most $4 \cdot 6 = 24$ successful moves. A correct program gets `OK`.

In the second room the room is a single dirty cell ($N = 1$). Every move fails, because it would leave the room. The robot only has to call `clean()` once.

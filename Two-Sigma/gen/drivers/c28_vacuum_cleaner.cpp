// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    int t;
    cin >> t;
    while (t--) {
        int R, C, r, c;
        cin >> R >> C >> r >> c;
        vector<string> grid(R);
        for (auto& row : grid) {
            cin >> row;
        }
        cout << checkRoom(grid, r, c, [](Robot& robot) {
            Solution s(robot);
            s.cleanHouse();
        }) << "\n";
    }
}
#endif

// A13. Malloc
//
// Simulate a memory allocator over an int array `mem` of size n, using array
// indices as addresses. Implement malloc(size) and free(ptr). All bookkeeping must
// live inside mem itself: no auxiliary containers proportional to n.
//
// Rules:
//   - Every chunk is preceded by a 2-cell header inside mem; malloc returns the
//     index of the first payload cell (the cell right after the header).
//     Initially the whole array is one free chunk: header at 0, payload from 2.
//   - First-fit: scan chunks from index 0 and take the first free chunk whose
//     payload capacity >= size.
//   - Split: if the leftover (payload capacity - size) is > 2 cells, the chunk is
//     split, and the leftover becomes a new free chunk (2-cell header + payload)
//     right after the allocated payload. Otherwise the whole chunk is handed out.
//   - malloc returns -1 when nothing fits, or when size <= 0.
//   - free(ptr) merges the chunk with the next chunk and with the previous chunk
//     when they are free, so adjacent free chunks never stay separate.
//     ptr is always a live pointer returned by malloc.
//   - Payload cells belong to the caller: the tests write arbitrary values into them
//     through at() and expect them untouched until freed.
//   The tests check exact returned addresses.
//
// Constraints: 3 <= n <= 2e5, up to ~1000 live blocks.
//
// Input:  n Q, then Q commands:
//           MALLOC size          prints the returned address
//           FREE p
//           WRITE p len val      sets at(p) .. at(p+len-1) = val (inside a live payload)
//           CHECK p len val      prints OK if all those cells still equal val, else CORRUPT
// Output: one line per MALLOC and per CHECK.


#include <bits/stdc++.h>
using namespace std;

class Allocator {
public:
    explicit Allocator(int n) : mem(n, 0) {
        // your code here
    }

    int malloc(int size) {
        // your code here
        return -1;
    }

    void free(int ptr) {
        // your code here
    }

    // Provided: raw access so the tests can read and write payload cells.
    int& at(int addr) { return mem[addr]; }

private:
    vector<int> mem;
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Allocator alloc(n);
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "MALLOC") {
            int size;
            cin >> size;
            cout << alloc.malloc(size) << "\n";
        } else if (cmd == "FREE") {
            int p;
            cin >> p;
            alloc.free(p);
        } else if (cmd == "WRITE") {
            int p, len, val;
            cin >> p >> len >> val;
            for (int i = 0; i < len; i++) {
                alloc.at(p + i) = val;
            }
        } else if (cmd == "CHECK") {
            int p, len, val;
            cin >> p >> len >> val;
            bool ok = true;
            for (int i = 0; i < len; i++) {
                if (alloc.at(p + i) != val) {
                    ok = false;
                }
            }
            cout << (ok ? "OK" : "CORRUPT") << "\n";
        }
    }
}
#endif

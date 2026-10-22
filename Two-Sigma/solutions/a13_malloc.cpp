// Reference solution for A13. Spoilers.
//
// Key ideas:
//   1. Implicit free list inside mem. Every chunk starts with a 2-cell header:
//        mem[h]     = payload capacity
//        mem[h + 1] = 1 if free, 0 if used
//      The payload starts at h + 2, and the next chunk's header is at h + 2 + capacity.
//      Walking header -> next header from 0 visits every chunk in address order.
//   2. malloc = first fit: walk from 0, take the first free chunk with capacity >= size.
//      Split only if the leftover is > 2 (room for a header AND at least 1 payload cell);
//      otherwise hand out the whole chunk, capacity unchanged.
//   3. free = walk from 0 to find the chunk (remembering the previous header), mark it free,
//      merge the NEXT chunk into it if free, then merge it into the PREVIOUS chunk if free.
//      Next first, so a previous-merge swallows everything in one go.
//
// Cost: O(number of chunks) per malloc/free; no extra memory beyond mem.
#include <bits/stdc++.h>
using namespace std;

class Allocator {
public:
    explicit Allocator(int n) : mem(n, 0) {
        if (n > HEADER) {  // one big free chunk covering everything
            setHeader(0, n - HEADER, true);
        }
    }

    int malloc(int size) {
        int n = mem.size();
        if (size <= 0 || n <= HEADER) {
            return -1;
        }
        for (int h = 0; h < n; h = nextHeader(h)) {
            if (!isFree(h) || capacity(h) < size) {
                continue;
            }
            int leftover = capacity(h) - size;
            if (leftover > HEADER) {
                // split: [header|size cells][header|leftover - 2 cells]
                int rest = h + HEADER + size;
                setHeader(rest, leftover - HEADER, true);
                mem[h] = size;
            }
            mem[h + 1] = 0;  // used
            return h + HEADER;  // address of the first payload cell
        }
        return -1;
    }

    void free(int ptr) {
        int n = mem.size();
        // find the header of ptr, remembering the chunk before it
        int prev = -1;
        int h = 0;
        while (h < n && h + HEADER != ptr) {
            prev = h;
            h = nextHeader(h);
        }
        if (h >= n) {
            return;
        }
        mem[h + 1] = 1;  // free

        int next = nextHeader(h);
        if (next < n && isFree(next)) {
            mem[h] += HEADER + capacity(next);  // absorb next (its header becomes payload)
        }
        if (prev != -1 && isFree(prev)) {
            mem[prev] += HEADER + capacity(h);  // previous absorbs this one
        }
    }

    int& at(int addr) { return mem[addr]; }

private:
    static const int HEADER = 2;
    vector<int> mem;

    int capacity(int h) const { return mem[h]; }
    bool isFree(int h) const { return mem[h + 1] == 1; }
    int nextHeader(int h) const { return h + HEADER + mem[h]; }

    void setHeader(int h, int cap, bool free) {
        mem[h] = cap;
        mem[h + 1] = free ? 1 : 0;
    }
};

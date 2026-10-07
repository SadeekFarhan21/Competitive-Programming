// A11. Merge Stream
//
// You receive N streams. Each stream is sorted by timestamp, and its data values
// are delta-encoded: each element's data is the difference from the previous
// element's absolute value in the same stream. getNextElement() returns the next
// element in global timestamp order, with its data delta-encoded against the
// previous OUTPUT element. Streams can be large and must not be modified.
//
// Rules:
//   - Stream i in a later mergeStreams() call continues stream i from earlier
//     calls: its first delta is relative to that stream's last absolute value
//     (0 if the stream has never been seen).
//   - Output is in global timestamp order. Equal timestamps: lower stream index
//     first, then original order within the stream.
//   - Output data = absolute value - previous OUTPUT absolute value (0 initially,
//     persists across calls).
//   - Elements not yet returned stay queued when mergeStreams() is called again.
//   - Within a stream, timestamps never decrease (also across calls).
//   - getNextElement() returns nullopt when nothing is queued.
//
// Constraints: up to 4000 streams, up to 1e6 elements in total; absolute values fit in int32.
//
// Input:  Q, then Q commands:
//           MERGE k          followed by k lines, line i = stream i:
//                            m d1 t1 d2 t2 ... dm tm   (delta data, timestamp pairs)
//           NEXT
//           DRAIN c          calls getNextElement() up to c times (stops at nullopt)
// Output: per NEXT: "data timestamp", or "NONE" when nothing is queued.
//         per DRAIN: "<elements returned> <checksum of the returned (data, timestamp) sequence>".
#include <bits/stdc++.h>
using namespace std;

struct Element {
    int32_t data;
    int64_t timestamp;
};

class StreamsMerger {
public:
    void mergeStreams(const vector<vector<Element>>& streams) {
        // your code here
    }

    optional<Element> getNextElement() {
        // your code here
        return nullopt;
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    StreamsMerger merger;
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "MERGE") {
            int k;
            cin >> k;
            vector<vector<Element>> streams(k);
            for (auto& s : streams) {
                int m;
                cin >> m;
                s.resize(m);
                for (auto& e : s) {
                    long long d;
                    cin >> d >> e.timestamp;
                    e.data = (int32_t)d;
                }
            }
            merger.mergeStreams(streams);
        } else if (cmd == "NEXT") {
            optional<Element> e = merger.getNextElement();
            if (e) {
                cout << e->data << " " << e->timestamp << "\n";
            } else {
                cout << "NONE\n";
            }
        } else if (cmd == "DRAIN") {
            long long c;
            cin >> c;
            long long popped = 0;
            unsigned long long hash = 0;
            while (popped < c) {
                optional<Element> e = merger.getNextElement();
                if (!e) {
                    break;
                }
                hash = hash * 1000003ULL + (unsigned long long)(long long)e->data;
                hash = hash * 1000003ULL + (unsigned long long)e->timestamp;
                popped++;
            }
            cout << popped << " " << hash << "\n";
        }
    }
}
#endif

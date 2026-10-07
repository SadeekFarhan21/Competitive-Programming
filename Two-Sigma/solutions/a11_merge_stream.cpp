// Reference solution for A11. Spoilers.
//
// Four ideas:
//   1. Decode each stream to absolute values as it arrives (running sum per stream,
//      kept across calls). Copy into a queue: the caller's vectors may die after the call.
//   2. The heap holds only each stream's HEAD: (head timestamp, stream index).
//      -> within-stream order is automatic, equal timestamps pop the lower index first,
//         and the heap never holds more than N entries.
//   3. Push a stream's head only when its queue goes empty -> non-empty;
//      otherwise its head is already in the heap (a duplicate would be popped twice).
//   4. Output delta = absolute value - previous RETURNED value (starts at 0, kept across calls).
//
// 64-bit everywhere inside: timestamps are int64, and the difference of two int32
// values can exceed int32, so subtract in int64 and cast only at the end.
//
// Cost: O(log N) per element in and out; memory O(elements not yet returned).
#include <bits/stdc++.h>
using namespace std;

struct Element {
    int32_t data;     // delta-encoded
    int64_t timestamp;
};

class StreamsMerger {
public:
    void mergeStreams(const vector<vector<Element>>& streams) {
        // a later call may bring more streams than we've seen; new ones start from 0
        if (streams.size() > queuedPerStream.size()) {
            lastValueInStream.resize(streams.size(), 0);
            queuedPerStream.resize(streams.size());
        }
        for (int i = 0; i < (int)streams.size(); i++) {
            bool wasEmpty = queuedPerStream[i].empty();
            for (const Element& e : streams[i]) {
                lastValueInStream[i] += e.data;  // idea 1: delta -> absolute value
                queuedPerStream[i].push_back({e.timestamp, lastValueInStream[i]});
            }
            if (wasEmpty) {
                pushHeadIfAny(i);  // idea 3: if it wasn't empty, its head is already in `heads`
            }
        }
    }

    optional<Element> getNextElement() {
        if (heads.empty()) {
            return nullopt;
        }
        StreamHead head = heads.top();  // earliest timestamp, lowest stream index on ties
        heads.pop();

        deque<Decoded>& queue = queuedPerStream[head.streamIndex];
        Decoded next = queue.front();
        queue.pop_front();
        pushHeadIfAny(head.streamIndex);  // that stream's next element becomes its head

        Element out{(int32_t)(next.value - lastValueReturned), next.timestamp};  // idea 4
        lastValueReturned = next.value;
        return out;
    }

private:
    struct Decoded {
        int64_t timestamp;
        int64_t value;  // absolute value, not a delta
    };

    struct StreamHead {
        int64_t timestamp;
        int streamIndex;
    };

    // priority_queue pops the "largest", so "a is worse than b" means a pops later:
    // later timestamp, or same timestamp and higher stream index.
    struct PopsLater {
        bool operator()(const StreamHead& a, const StreamHead& b) const {
            if (a.timestamp != b.timestamp) return a.timestamp > b.timestamp;
            return a.streamIndex > b.streamIndex;
        }
    };

    vector<int64_t> lastValueInStream;         // last absolute value decoded, per stream
    int64_t lastValueReturned = 0;             // absolute value of the last element we returned
    vector<deque<Decoded>> queuedPerStream;    // decoded, not yet returned, per stream
    priority_queue<StreamHead, vector<StreamHead>, PopsLater> heads;  // idea 2: one entry per non-empty stream

    void pushHeadIfAny(int i) {
        if (!queuedPerStream[i].empty()) {
            heads.push({queuedPerStream[i].front().timestamp, i});
        }
    }
};

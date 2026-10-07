// Reference solution for B16. Spoilers.
//
// Key ideas:
//   1. Count each character. Every distinct character is a leaf with key = itself.
//   2. Min-heap ordered by (frequency, key). An internal node's key is the smallest
//      character in its subtree, which is min(key of x, key of y). This pair is the
//      whole tie-break rule, so the tree (and every bit) is deterministic.
//   3. Pop x, then y. Parent = (x.freq + y.freq), left = x (edge '0'), right = y ('1').
//      Push the parent back. Repeat until one node is left: that is the root.
//   4. DFS from the root collecting '0'/'1' to get each character's code.
//      Special case: one distinct character -> the root is a leaf -> its code is "0".
//   5. Decode: walk from the root, '0' = left, '1' = right; at a leaf, output its
//      character and jump back to the root. Works because no code is a prefix of another.
//
// Cost: build O(n + k log k) for k distinct chars; encode/decode O(output length).
#include <bits/stdc++.h>
using namespace std;

class Huffman {
public:
    string encode(const string& s) {
        reset();
        if (s.empty()) {
            return "";
        }
        buildTree(s);
        string path;
        assignCodes(root, path);

        string bits;
        for (unsigned char c : s) {
            bits += code[c];
        }
        return bits;
    }

    string decode(const string& bits) {
        string text;
        if (root < 0) {
            return text;  // nothing was encoded
        }
        if (isLeaf(root)) {
            // idea 4: one distinct character, every '0' is one copy of it
            return string(bits.size(), (char)nodes[root].key);
        }
        int at = root;
        for (char b : bits) {
            at = (b == '0') ? nodes[at].left : nodes[at].right;
            if (isLeaf(at)) {
                text += (char)nodes[at].key;
                at = root;
            }
        }
        return text;
    }

private:
    struct Node {
        long long freq;
        unsigned char key;  // smallest character in this subtree
        int left = -1;      // child indices into `nodes`; -1 means leaf
        int right = -1;
    };

    vector<Node> nodes;  // nodes live in a vector, referenced by index
    int root = -1;
    string code[256];    // code[c] = bit string for byte c

    bool isLeaf(int i) const { return nodes[i].left < 0; }

    void reset() {
        nodes.clear();
        root = -1;
        for (string& c : code) {
            c.clear();
        }
    }

    void buildTree(const string& s) {
        long long freq[256] = {};
        for (unsigned char c : s) {
            freq[c]++;
        }

        // idea 2: (frequency, key, node index), smallest first
        using Entry = tuple<long long, unsigned char, int>;
        priority_queue<Entry, vector<Entry>, greater<Entry>> heap;
        for (int c = 0; c < 256; c++) {
            if (freq[c] > 0) {
                nodes.push_back({freq[c], (unsigned char)c});
                heap.push({freq[c], (unsigned char)c, (int)nodes.size() - 1});
            }
        }

        // idea 3: merge the two smallest until one node is left
        while (heap.size() > 1) {
            auto [freqX, keyX, x] = heap.top();
            heap.pop();
            auto [freqY, keyY, y] = heap.top();
            heap.pop();
            unsigned char key = min(keyX, keyY);
            nodes.push_back({freqX + freqY, key, x, y});  // x on the left = '0'
            heap.push({freqX + freqY, key, (int)nodes.size() - 1});
        }
        root = get<2>(heap.top());
    }

    // idea 4: root-to-leaf path = code
    void assignCodes(int at, string& path) {
        if (isLeaf(at)) {
            code[nodes[at].key] = path.empty() ? "0" : path;
            return;
        }
        path.push_back('0');
        assignCodes(nodes[at].left, path);
        path.back() = '1';
        assignCodes(nodes[at].right, path);
        path.pop_back();
    }
};

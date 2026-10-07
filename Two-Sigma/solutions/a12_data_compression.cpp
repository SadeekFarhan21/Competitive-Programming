// Reference solution for A12. Spoilers.
//
// Huffman coding. Key ideas:
//   1. Count how often each byte appears. Every distinct byte is a leaf.
//   2. Min-heap on frequency: pop the two rarest nodes, join them under a new parent
//      whose frequency is their sum, push the parent back. Repeat until one node is left
//      (the root). Rare bytes end up deep (long codes), common ones shallow (short codes).
//   3. A byte's code = the path from the root to its leaf (left = '0', right = '1').
//      No code is a prefix of another because only leaves carry bytes.
//   4. Decode by walking the tree bit by bit; at a leaf, output its byte and restart at the root.
//   5. Edge cases: "" -> "", and a single distinct byte gets the code "0" (a dummy root
//      with that leaf as its left child), so every byte still costs exactly 1 bit.
//
// Cost: O(n + k log k) to encode with k distinct bytes, O(total bits) to decode.
#include <bits/stdc++.h>
using namespace std;

class Codec {
public:
    string encode(const string& a) {
        nodes.clear();
        root = -1;
        for (string& c : codes) c.clear();
        if (a.empty()) {
            return "";
        }

        // 1) frequencies (index by unsigned char so bytes >= 128 work)
        long long freq[256] = {};
        for (unsigned char c : a) freq[c]++;

        // 2) min-heap of (frequency, node index)
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;
        for (int c = 0; c < 256; c++) {
            if (freq[c] > 0) {
                nodes.push_back({(unsigned char)c, -1, -1});  // leaf
                heap.push({freq[c], (int)nodes.size() - 1});
            }
        }

        if (heap.size() == 1) {
            // one distinct byte: dummy root, leaf on the left -> code "0"
            nodes.push_back({0, heap.top().second, -1});
            root = (int)nodes.size() - 1;
        } else {
            while (heap.size() > 1) {
                auto [freqA, a1] = heap.top();
                heap.pop();
                auto [freqB, b1] = heap.top();
                heap.pop();
                nodes.push_back({0, a1, b1});  // internal node: left = a1, right = b1
                heap.push({freqA + freqB, (int)nodes.size() - 1});
            }
            root = heap.top().second;
        }

        // 3) codebook, then concatenate the codes
        string path;
        buildCodes(root, path);
        string out;
        for (unsigned char c : a) out += codes[c];
        return out;
    }

    string decode(const string& bits) {
        string out;
        int cur = root;
        for (char b : bits) {
            cur = (b == '0') ? nodes[cur].left : nodes[cur].right;
            if (isLeaf(cur)) {
                out += (char)nodes[cur].ch;
                cur = root;  // start the next code from the top
            }
        }
        return out;
    }

private:
    struct Node {
        unsigned char ch;  // only meaningful for leaves
        int left, right;   // -1 if absent
    };
    vector<Node> nodes;
    int root = -1;
    string codes[256];

    bool isLeaf(int u) const { return nodes[u].left == -1 && nodes[u].right == -1; }

    // DFS from the root, recording the path; at a leaf the path is its code.
    void buildCodes(int u, string& path) {
        if (isLeaf(u)) {
            codes[nodes[u].ch] = path;
            return;
        }
        if (nodes[u].left != -1) {
            path.push_back('0');
            buildCodes(nodes[u].left, path);
            path.pop_back();
        }
        if (nodes[u].right != -1) {
            path.push_back('1');
            buildCodes(nodes[u].right, path);
            path.pop_back();
        }
    }
};

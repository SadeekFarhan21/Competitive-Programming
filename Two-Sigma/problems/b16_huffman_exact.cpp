// B16. Huffman Encode / Decode with exact tie-breaking (strict version of A12)
//
// Build a binary code for each character from a frequency tree, then implement
// encode(s) and decode(bits). Unlike A12, the exact bit string is checked, so the
// tree must be built with exactly these rules:
//
//   1. Count the frequency of every distinct character in s. Each one is a leaf.
//   2. Every node has a key: a leaf's key is its character; an internal node's key is
//      the smallest character anywhere in its subtree.
//   3. Repeatedly remove the two smallest nodes by (frequency, key): first x, then y.
//      Make a parent with frequency x + y whose LEFT child is x (edge '0') and RIGHT
//      child is y (edge '1'). Put the parent back. Stop when one node is left.
//   4. A character's code is the edge labels on the path from the root to its leaf.
//   5. With exactly one distinct character, its code is "0". encode("") == "".
//   6. decode(bits) receives the output of the most recent encode and must use that tree.
//
// Example: s = "aabbbc" -> frequencies a:2, b:3, c:1
//   pop (1,c) and (2,a) -> parent (3, key a): left c = "0", right a = "1"
//   pop (3,a-node) and (3,b) -> root: left a-node = "0", right b = "1"
//   codes: c = "00", a = "01", b = "1"  ->  encode("aabbbc") = "010111100"
//
// Input:  T, then T lines, each one string s (printable ASCII, no spaces, non-empty).
// Output: per string, two lines: encode(s), then "MATCH" if decode(encode(s)) == s,
//         else "MISMATCH".
// Constraints: |s| <= 1e5, sum of |s| <= 2e5.
#include <bits/stdc++.h>
using namespace std;

class Huffman {
public:
    string encode(const string& s) {
        // your code here
        return "";
    }

    string decode(const string& bits) {
        // your code here
        return "";
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    Huffman h;
    while (t--) {
        string s;
        cin >> s;
        string bits = h.encode(s);
        cout << bits << "\n";
        cout << (h.decode(bits) == s ? "MATCH" : "MISMATCH") << "\n";
    }
}
#endif

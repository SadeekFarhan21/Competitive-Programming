// A12. Data Compression
//
// Implement encode(string) returning a string of '0'/'1' characters and
// decode(string) returning the original string. Calls come in the order
// encode(A), decode(A'), encode(B), decode(B'), ... where A' is the output of
// encode(A).
//
// Rules:
//   - decode(encode(s)) == s for any bytes (including '\0' and chars >= 128).
//   - encode output contains only '0' and '1'.
//   - Each character must be assigned a fixed bit string, and no character's bit
//     string may be a prefix of another's. The encoded length must be the minimum
//     possible among all such assignments for s.
//   - With a single distinct character, each character costs exactly 1 bit.
//   - encode("") == "" and decode("") == "".
//   - decode() only ever receives the output of the most recent encode().
//
// Constraints: |s| <= 1e6.
//
// Input:  Q, then Q commands:
//           ENCODE s         s is a single token of printable, non-space characters
//           ENCODEB n        followed by a line of n byte values (0..255); n may be 0
//           DECODE           decodes the output of the most recent encode
// Output: per ENCODE/ENCODEB: "<encoded length> OK" (or "BAD" if the output has
//         characters other than '0'/'1'); per DECODE: "MATCH" if it returned the
//         original string, else "MISMATCH". The bit string itself is not printed,
//         so any valid minimum-length code is accepted.
#include <bits/stdc++.h>
using namespace std;

class Codec {
public:
    string encode(const string& a) {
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
    Codec codec;
    string lastInput, lastBits;
    int q;
    cin >> q;
    while (q--) {
        string cmd;
        cin >> cmd;
        if (cmd == "ENCODE" || cmd == "ENCODEB") {
            string s;
            if (cmd == "ENCODE") {
                cin >> s;
            } else {
                int n;
                cin >> n;
                for (int i = 0; i < n; i++) {
                    int b;
                    cin >> b;
                    s += (char)b;
                }
            }
            lastInput = s;
            lastBits = codec.encode(s);
            bool only01 = true;
            for (char c : lastBits) {
                if (c != '0' && c != '1') {
                    only01 = false;
                }
            }
            cout << lastBits.size() << " " << (only01 ? "OK" : "BAD") << "\n";
        } else if (cmd == "DECODE") {
            string back = codec.decode(lastBits);
            cout << (back == lastInput ? "MATCH" : "MISMATCH") << "\n";
        }
    }
}
#endif

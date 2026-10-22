// B15. In-Memory DB
//
// Implement an in-memory database over pre-tokenized SQL-like statements:
// CREATE TABLE, INSERT INTO, and SELECT ... WHERE with AND conditions only
// (no OR, no nesting). SELECT returns the matching row indices.
//
// Statement shapes (exact tokens):
//   CREATE TABLE <t> ( <col> , <col> , ... )
//   INSERT INTO <t> ( <v> , <v> , ... )          values in column order
//   SELECT FROM <t>
//   SELECT FROM <t> WHERE ( <col> <op> <v> AND <col> <op> <v> ... )
//
// Rules:
//   - All values are integers (may be negative).
//   - Rows of a table are numbered 0, 1, 2, ... in insertion order.
//   - CREATE and INSERT return {}.
//   - SELECT returns matching row indices in ascending order; without WHERE, all rows.
//   - <op> is one of  =  !=  <  <=  >  >=   ; a column may appear in several conditions.
//   - Unknown table, or a WHERE on an unknown column -> {}.
//   - Several tables can exist at once; each has its own row numbering.
//
// Constraints: values fit in 32-bit int; up to 10 columns per table; up to 4e4 rows
// in total; up to 1000 SELECT statements with up to 6 conditions each.
//
// Input: one statement per line (tokens separated by spaces), until end of input.
// Output: for each SELECT, one line with the row indices space-separated, or EMPTY.
#include <bits/stdc++.h>
using namespace std;

class InMemoryDB {
public:
    vector<int> execute(const vector<string>& tokens) {
        // your code here
        return {};
    }
};

// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    InMemoryDB db;
    string line;
    while (getline(cin, line)) {
        istringstream ss(line);
        vector<string> tokens;
        string tok;
        while (ss >> tok) {
            tokens.push_back(tok);
        }
        if (tokens.empty()) {
            continue;
        }
        vector<int> res = db.execute(tokens);
        if (tokens[0] == "SELECT") {
            if (res.empty()) {
                cout << "EMPTY\n";
            } else {
                for (int i = 0; i < (int)res.size(); i++) {
                    if (i > 0) {
                        cout << " ";
                    }
                    cout << res[i];
                }
                cout << "\n";
            }
        }
    }
}
#endif

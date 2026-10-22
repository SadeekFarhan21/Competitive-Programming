// Reference solution for B15. Spoilers.
//
// Key ideas:
//   1. Statements are pre-tokenized with fixed shapes, so "parsing" is just reading
//      tokens at known positions. Dispatch on the first token.
//        CREATE TABLE t ( c1 , c2 , ... )            names at 4, 6, 8, ...
//        INSERT INTO  t ( v1 , v2 , ... )            values at 4, 6, 8, ...
//        SELECT FROM  t WHERE ( c op v AND c op v )  conditions start at 5, step 4
//   2. A table = column name -> column index, plus a vector of rows (each row a
//      vector of values in column order). Row number = position in that vector.
//   3. SELECT: turn each condition into (column index, op, value) once, then scan
//      every row and keep it only if ALL conditions hold.
//   4. Unknown table, or a condition on an unknown column -> {}.
//
// Cost: CREATE/INSERT O(columns); SELECT O(rows * conditions).
#include <bits/stdc++.h>
using namespace std;

class InMemoryDB {
public:
    vector<int> execute(const vector<string>& tokens) {
        if (tokens.empty()) {
            return {};
        }
        const string& command = tokens[0];
        if (command == "CREATE") {
            createTable(tokens);
        } else if (command == "INSERT") {
            insertRow(tokens);
        } else if (command == "SELECT") {
            return select(tokens);
        }
        return {};
    }

private:
    struct Table {
        unordered_map<string, int> columnIndex;  // column name -> position in a row
        vector<vector<long long>> rows;          // rows[r] = values in column order
    };

    struct Condition {
        int column;
        string op;
        long long value;
    };

    unordered_map<string, Table> tables;

    // Tokens at start, start + 2, start + 4, ... until ")": skips the "," separators.
    static vector<string> readList(const vector<string>& tokens, int start) {
        vector<string> items;
        for (int i = start; i < (int)tokens.size() && tokens[i] != ")"; i += 2) {
            items.push_back(tokens[i]);
        }
        return items;
    }

    static bool holds(long long cell, const string& op, long long value) {
        if (op == "=") return cell == value;
        if (op == "!=") return cell != value;
        if (op == "<") return cell < value;
        if (op == "<=") return cell <= value;
        if (op == ">") return cell > value;
        if (op == ">=") return cell >= value;
        return false;  // unknown operator matches nothing
    }

    // CREATE TABLE <t> ( <col> , <col> , ... )
    void createTable(const vector<string>& tokens) {
        Table table;
        vector<string> columns = readList(tokens, 4);
        for (int i = 0; i < (int)columns.size(); i++) {
            table.columnIndex[columns[i]] = i;
        }
        tables[tokens[2]] = table;
    }

    // INSERT INTO <t> ( <v> , <v> , ... )
    void insertRow(const vector<string>& tokens) {
        auto found = tables.find(tokens[2]);
        if (found == tables.end()) {
            return;
        }
        vector<long long> row;
        for (const string& v : readList(tokens, 4)) {
            row.push_back(stoll(v));
        }
        found->second.rows.push_back(row);
    }

    // SELECT FROM <t> [WHERE ( <col> <op> <v> AND ... )]
    vector<int> select(const vector<string>& tokens) {
        auto found = tables.find(tokens[2]);
        if (found == tables.end()) {
            return {};
        }
        const Table& table = found->second;

        // idea 3: resolve every condition up front
        vector<Condition> conditions;
        if (tokens.size() > 3 && tokens[3] == "WHERE") {
            // tokens[i] = col, [i+1] = op, [i+2] = value, [i+3] = AND or ")"
            for (int i = 5; i + 2 < (int)tokens.size() && tokens[i] != ")"; i += 4) {
                auto column = table.columnIndex.find(tokens[i]);
                if (column == table.columnIndex.end()) {
                    return {};  // idea 4
                }
                conditions.push_back({column->second, tokens[i + 1], stoll(tokens[i + 2])});
            }
        }

        vector<int> matching;
        for (int r = 0; r < (int)table.rows.size(); r++) {
            bool allHold = true;
            for (const Condition& c : conditions) {
                if (!holds(table.rows[r][c.column], c.op, c.value)) {
                    allHold = false;
                    break;
                }
            }
            if (allHold) {
                matching.push_back(r);
            }
        }
        return matching;
    }
};

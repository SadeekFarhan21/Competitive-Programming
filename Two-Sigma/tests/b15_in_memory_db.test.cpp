#ifndef HARNESS
#define HARNESS
#endif
#include "harness.h"
#include "b15_in_memory_db.cpp"
#undef int  // in case the solution uses #define int long long

using VI = vector<int>;

static vector<string> T(const string& s) {
    istringstream ss(s);
    vector<string> r;
    string x;
    while (ss >> x) r.push_back(x);
    return r;
}

static string createStmt(const string& t, const vector<string>& cols) {
    string s = "CREATE TABLE " + t + " (";
    for (int i = 0; i < (int)cols.size(); i++) s += (i ? " , " : " ") + cols[i];
    return s + " )";
}
static string insertStmt(const string& t, const vector<long long>& vals) {
    string s = "INSERT INTO " + t + " (";
    for (int i = 0; i < (int)vals.size(); i++) s += (i ? " , " : " ") + to_string(vals[i]);
    return s + " )";
}

struct Cond { string col, op; long long v; };

static string selectStmt(const string& t, const vector<Cond>& conds) {
    string s = "SELECT FROM " + t;
    if (conds.empty()) return s;
    s += " WHERE (";
    for (int i = 0; i < (int)conds.size(); i++) {
        if (i) s += " AND";
        s += " " + conds[i].col + " " + conds[i].op + " " + to_string(conds[i].v);
    }
    return s + " )";
}

static bool cmp(long long x, const string& op, long long v) {
    if (op == "=") return x == v;
    if (op == "!=") return x != v;
    if (op == "<") return x < v;
    if (op == "<=") return x <= v;
    if (op == ">") return x > v;
    return x >= v;
}

int main() {
    {
        CASE("prompt example");
        InMemoryDB db;
        CHECK_EQ(db.execute(T("CREATE TABLE t ( age , height )")), VI{});
        CHECK_EQ(db.execute(T("INSERT INTO t ( 30 , 70 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( height = 70 AND age >= 25 )")), VI{0});
    }
    {
        InMemoryDB db;
        db.execute(T("CREATE TABLE t ( age , height )"));
        db.execute(T("INSERT INTO t ( 30 , 70 )"));
        db.execute(T("INSERT INTO t ( 20 , 70 )"));
        db.execute(T("INSERT INTO t ( 25 , 65 )"));
        db.execute(T("INSERT INTO t ( -5 , 70 )"));
        db.execute(T("INSERT INTO t ( 40 , 80 )"));

        CASE("select without WHERE");
        CHECK_EQ(db.execute(T("SELECT FROM t")), (VI{0, 1, 2, 3, 4}));

        CASE("each operator on its own");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age = 25 )")), (VI{2}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age != 30 )")), (VI{1, 2, 3, 4}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age < 25 )")), (VI{1, 3}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age <= 25 )")), (VI{1, 2, 3}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age > 25 )")), (VI{0, 4}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age >= 25 )")), (VI{0, 2, 4}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( height = 70 )")), (VI{0, 1, 3}));

        CASE("negative values");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age < 0 )")), (VI{3}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age = -5 )")), (VI{3}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age > -6 AND age < -4 )")), (VI{3}));

        CASE("same column twice");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age > 10 AND age < 35 )")), (VI{0, 1, 2}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age >= 25 AND age <= 25 )")), (VI{2}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age > 30 AND age < 30 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age != 20 AND age != 40 AND age != -5 )")), (VI{0, 2}));

        CASE("three conditions, columns in any order");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( height = 70 AND age > 0 AND age != 20 )")), (VI{0}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age >= 20 AND height >= 70 )")), (VI{0, 1, 4}));

        CASE("no rows match");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( height > 1000 )")), VI{});

        CASE("unknown table");
        CHECK_EQ(db.execute(T("SELECT FROM nope")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM nope WHERE ( age = 30 )")), VI{});

        CASE("unknown column");
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( weight = 3 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( age = 30 AND weight = 3 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( weight != 3 AND age = 30 )")), VI{});

        CASE("second table has its own rows");
        db.execute(T("CREATE TABLE u ( x )"));
        CHECK_EQ(db.execute(T("SELECT FROM u")), VI{});
        db.execute(T("INSERT INTO u ( 1 )"));
        db.execute(T("INSERT INTO u ( 2 )"));
        CHECK_EQ(db.execute(T("SELECT FROM u WHERE ( x >= 2 )")), (VI{1}));
        CHECK_EQ(db.execute(T("SELECT FROM u")), (VI{0, 1}));
        CHECK_EQ(db.execute(T("SELECT FROM t WHERE ( x = 1 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM u WHERE ( age = 30 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM t")), (VI{0, 1, 2, 3, 4}));

        CASE("insert into unknown table");
        CHECK_EQ(db.execute(T("INSERT INTO nope ( 1 , 2 )")), VI{});
        CHECK_EQ(db.execute(T("SELECT FROM nope")), VI{});
    }
    {
        CASE("int extremes");
        InMemoryDB db;
        db.execute(T("CREATE TABLE e ( a , b , c )"));
        db.execute(T("INSERT INTO e ( 2147483647 , -2147483648 , 0 )"));
        db.execute(T("INSERT INTO e ( -2147483648 , 2147483647 , 0 )"));
        CHECK_EQ(db.execute(T("SELECT FROM e WHERE ( a = 2147483647 )")), (VI{0}));
        CHECK_EQ(db.execute(T("SELECT FROM e WHERE ( b <= -2147483648 )")), (VI{0}));
        CHECK_EQ(db.execute(T("SELECT FROM e WHERE ( a < 2147483647 AND c = 0 )")), (VI{1}));
        CHECK_EQ(db.execute(T("SELECT FROM e WHERE ( c = 0 AND c >= 0 AND c <= 0 AND c != 1 AND c > -1 AND c < 1 )")),
                 (VI{0, 1}));
    }
    {
        CASE("column names that look like keywords or numbers");
        InMemoryDB db;
        db.execute(T("CREATE TABLE data ( id , value , x1 )"));
        db.execute(T("INSERT INTO data ( 1 , 10 , 7 )"));
        db.execute(T("INSERT INTO data ( 2 , 20 , 7 )"));
        CHECK_EQ(db.execute(T("SELECT FROM data WHERE ( value >= 15 AND x1 = 7 )")), (VI{1}));
        CHECK_EQ(db.execute(T("SELECT FROM data WHERE ( id = 1 )")), (VI{0}));
    }

    CASE("random tables vs brute force");
    mt19937 rng(8);
    vector<string> ops = {"=", "!=", "<", "<=", ">", ">="};
    bool reported = false;
    for (int it = 0; it < 400 && !reported; it++) {
        InMemoryDB db;
        int ntables = rng() % 3 + 1;
        vector<vector<string>> cols(ntables);
        vector<vector<vector<long long>>> rows(ntables);
        string log;
        auto run = [&](const string& s) {
            log += "      " + s + "\n";
            return db.execute(T(s));
        };
        for (int t = 0; t < ntables; t++) {
            int nc = rng() % 4 + 1;
            for (int c = 0; c < nc; c++) cols[t].push_back("c" + to_string(c));
            run(createStmt("t" + to_string(t), cols[t]));
        }
        int steps = rng() % 40 + 1;
        for (int s = 0; s < steps && !reported; s++) {
            int t = rng() % ntables;
            string tn = "t" + to_string(t);
            if (rng() % 2) {
                vector<long long> r;
                for (size_t c = 0; c < cols[t].size(); c++) r.push_back((long long)(rng() % 7) - 3);
                rows[t].push_back(r);
                run(insertStmt(tn, r));
                continue;
            }
            int nconds = rng() % 5;
            vector<Cond> conds;
            bool unknown = false;
            for (int k = 0; k < nconds; k++) {
                int c = rng() % (cols[t].size() + (rng() % 10 == 0 ? 1 : 0));
                string cn = "c" + to_string(c);
                if (c >= (int)cols[t].size()) unknown = true;
                conds.push_back({cn, ops[rng() % 6], (long long)(rng() % 9) - 4});
            }
            VI exp;
            if (!unknown) {
                for (int r = 0; r < (int)rows[t].size(); r++) {
                    bool ok = true;
                    for (auto& cd : conds) {
                        if (!cmp(rows[t][r][stoi(cd.col.substr(1))], cd.op, cd.v)) ok = false;
                    }
                    if (ok) exp.push_back(r);
                }
            }
            VI got = run(selectStmt(tn, conds));
            if (got != exp) {
                cout << "      statements:\n" << log;
                CHECK_EQ(got, exp);
                reported = true;
            } else {
                CHECK(true);
            }
        }
    }

    {
        InMemoryDB db;
        vector<vector<string>> stmts;
        stmts.push_back(T("CREATE TABLE big ( a , b , c , d , e , f , g , h , i , j )"));
        vector<vector<long long>> rows;
        for (int r = 0; r < 40000; r++) {
            vector<long long> v;
            for (int c = 0; c < 10; c++) v.push_back((long long)(rng() % 2001) - 1000);
            rows.push_back(v);
            stmts.push_back(T(insertStmt("big", v)));
        }
        vector<vector<Cond>> queries;
        string names = "abcdefghij";
        for (int q = 0; q < 1000; q++) {
            vector<Cond> conds;
            for (int k = 0; k < 6; k++) {
                conds.push_back({string(1, names[rng() % 10]), ops[rng() % 6], (long long)(rng() % 2001) - 1000});
            }
            queries.push_back(conds);
        }
        vector<VI> results;
        TIMED("4e4 rows x 10 columns, 1000 selects with 6 conditions", 10000) {
            for (auto& s : stmts) db.execute(s);
            for (auto& q : queries) results.push_back(db.execute(T(selectStmt("big", q))));
        }
        CASE("large table spot checks");
        for (int q = 0; q < 10; q++) {
            VI exp;
            for (int r = 0; r < (int)rows.size(); r++) {
                bool ok = true;
                for (auto& cd : queries[q]) {
                    if (!cmp(rows[r][cd.col[0] - 'a'], cd.op, cd.v)) ok = false;
                }
                if (ok) exp.push_back(r);
            }
            CHECK_EQ(results[q], exp);
        }
    }

    return th::summary();
}

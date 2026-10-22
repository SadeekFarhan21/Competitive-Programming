// ===== I/O driver (do not edit) =====
#ifndef HARNESS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    auto m = make_unique<HashMap>();
    while (q--) {
        string op;
        cin >> op;
        if (op == "NEW") {
            m = make_unique<HashMap>();
        } else if (op == "NEWBAD") {
            m = make_unique<HashMap>(true);
        } else if (op == "PUT") {
            long long k, v;
            cin >> k >> v;
            m->put(k, v);
        } else if (op == "GET") {
            long long k;
            cin >> k;
            auto v = m->get(k);
            if (v) {
                cout << *v << "\n";
            } else {
                cout << "NONE\n";
            }
        } else if (op == "DEL") {
            long long k;
            cin >> k;
            cout << (m->remove(k) ? 1 : 0) << "\n";
        } else if (op == "SIZE") {
            cout << m->size() << "\n";
        } else if (op == "CAP") {
            cout << m->bucketCount() << "\n";
        }
    }
}
#endif

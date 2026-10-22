// Reference solution for A10 (Friends Invitation). Spoilers.
//
// Key ideas:
//   1. People are nodes, conflicts are edges; we want a MAXIMUM INDEPENDENT SET.
//      That is NP-hard in general, but there are at most 30 people, so search is fine.
//   2. Represent a set of people as a 64-bit mask. adj[v] = mask of v's conflicts.
//      The search works on `alive` = people not yet decided.
//   3. A person with <= 1 alive conflicts can always be taken (taking them is never worse
//      than taking their single neighbour). Otherwise branch on the person with the MOST
//      conflicts: either skip them, or take them and remove all their conflicts.
//      Branching on high degree removes many people per step, keeping the search small.
//
// Complexity: exponential in the worst case, but fast for n <= 30 thanks to the pruning.
#include <bits/stdc++.h>
using namespace std;

static uint64_t bit(int v) { return 1ULL << v; }

static int largestIndependentSet(uint64_t alive, const vector<uint64_t>& adj) {
    if (alive == 0) {
        return 0;
    }

    int branchVertex = -1, branchDegree = -1;
    for (int v = 0; v < 64; v++) {
        if (!(alive & bit(v))) continue;
        int degree = popcount(adj[v] & alive);  // conflicts among the undecided

        if (degree <= 1) {
            // safe greedy choice: take v, drop v and its (at most one) neighbour
            return 1 + largestIndependentSet(alive & ~bit(v) & ~adj[v], adj);
        }
        if (degree > branchDegree) {
            branchDegree = degree;
            branchVertex = v;
        }
    }

    int v = branchVertex;
    int skipV = largestIndependentSet(alive & ~bit(v), adj);
    int takeV = 1 + largestIndependentSet(alive & ~bit(v) & ~adj[v], adj);
    return max(skipV, takeV);
}

// compress arbitrary int ids to 0..n-1, in order of first appearance
void addPerson(map<int, int>& index, int person) {
    if (!index.count(person)) {
        int next = index.size();
        index[person] = next;
    }
}

int maxInvite(const vector<pair<int, int>>& conflicts) {
    map<int, int> index;
    for (const auto& [a, b] : conflicts) {
        addPerson(index, a);
        addPerson(index, b);
    }

    int n = index.size();
    vector<uint64_t> adj(n, 0);
    for (const auto& [a, b] : conflicts) {
        int u = index[a], v = index[b];
        if (u != v) {  // ignore (a, a): it is not a conflict between two people
            adj[u] |= bit(v);
            adj[v] |= bit(u);
        }
    }

    uint64_t everyone = (n == 64) ? ~0ULL : (bit(n) - 1);
    return largestIndependentSet(everyone, adj);
}

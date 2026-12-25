#include "testlib.h"
#include <algorithm>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int targetN;
    vector<int> parent;

    if (mode == 1) {
        int steps = rnd.next(1, 7);
        targetN = 1 + 2 * steps;
        parent.assign(targetN, 0);
        int cur = 0;
        int nextNode = 1;
        for (int s = 0; s < steps; ++s) {
            int c1 = nextNode++;
            int c2 = nextNode++;
            parent[c1] = cur;
            parent[c2] = cur;
            cur = rnd.next(0, 1) ? c1 : c2;
        }
    } else if (mode == 2) {
        targetN = rnd.next(3, 12);
        parent.assign(targetN, 0);
    } else {
        targetN = (mode == 4) ? rnd.next(3, 11) : rnd.next(3, 15);
        parent.clear();
        parent.push_back(-1);
        vector<int> internals = {0};
        vector<int> leaves;
        int c0 = rnd.next(2, min(targetN - 1, mode == 3 ? 4 : 3));
        for (int i = 0; i < c0; ++i) {
            int id = (int)parent.size();
            parent.push_back(0);
            leaves.push_back(id);
        }
        while ((int)parent.size() < targetN) {
            int rem = targetN - (int)parent.size();
            bool splitLeaf = (rem >= 2) && (rnd.next(0, 2) != 0);
            if (splitLeaf) {
                int idx = rnd.next(0, (int)leaves.size() - 1);
                int u = leaves[idx];
                leaves[idx] = leaves.back();
                leaves.pop_back();
                internals.push_back(u);
                int maxC = min(rem, mode == 3 ? 4 : 3);
                int c = rnd.next(2, maxC);
                for (int i = 0; i < c; ++i) {
                    int id = (int)parent.size();
                    parent.push_back(u);
                    leaves.push_back(id);
                }
            } else {
                int u = rnd.any(internals);
                int id = (int)parent.size();
                parent.push_back(u);
                leaves.push_back(id);
            }
        }
    }

    int n = (int)parent.size();
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; ++i) {
        adj[parent[i]].push_back(i);
    }

    vector<int> newId(n, -1);
    vector<int> newParent(n, -1);
    newId[0] = 0;
    vector<int> ready = adj[0];
    for (int id = 1; id < n; ++id) {
        int idx = rnd.next(0, (int)ready.size() - 1);
        int u = ready[idx];
        ready[idx] = ready.back();
        ready.pop_back();
        newId[u] = id;
        newParent[id] = newId[parent[u]];
        for (int v : adj[u]) {
            ready.push_back(v);
        }
    }

    int k = 0;
    for (int u = 0; u < n; ++u) {
        if (adj[u].empty()) k++;
    }

    vector<int> skills(k);
    if (mode == 4) {
        int sub = rnd.next(0, 2);
        for (int i = 0; i < k; ++i) {
            if (sub == 0) {
                skills[i] = 0;
            } else if (sub == 1) {
                skills[i] = rnd.next(0, 1) ? 0 : rnd.next(1, 1000000000);
            } else {
                skills[i] = rnd.next(900000000, 1000000000);
            }
        }
    } else {
        int lo = rnd.next(0, 5);
        int hi = rnd.next(lo, 50);
        for (int i = 0; i < k; ++i) {
            skills[i] = rnd.next(lo, hi);
        }
    }

    println(n, k);
    println(skills);
    for (int i = 1; i < n; ++i) {
        println(newParent[i]);
    }
    return 0;
}

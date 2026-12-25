#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n, m, k;
    vector<int> parent;
    vector<int> verts;
    vector<int> days, weights;

    if (mode == 0) {
        n = rnd.next(2, 12);
        m = rnd.next(1, n - 1);
        k = rnd.next(1, 15);
        parent.resize(n + 1);
        for (int i = 2; i <= n; ++i) {
            parent[i] = rnd.next(1, i - 1);
        }
        verts.resize(n - 1);
        iota(verts.begin(), verts.end(), 2);
        shuffle(verts.begin(), verts.end());
        verts.resize(m);
        int maxW = rnd.next(0, 1) ? 1 : rnd.next(2, 30);
        for (int j = 0; j < m; ++j) {
            days.push_back(rnd.next(1, k));
            weights.push_back(rnd.next(1, maxW));
        }
    } else if (mode == 1) {
        n = rnd.next(2, 12);
        m = rnd.next(1, n - 1);
        k = rnd.next(1, 12);
        parent.resize(n + 1);
        bool purePath = rnd.next(0, 1);
        for (int i = 2; i <= n; ++i) {
            if (purePath || rnd.next(0, 3) != 0) {
                parent[i] = i - 1;
            } else {
                parent[i] = rnd.next(1, i - 1);
            }
        }
        verts.resize(n - 1);
        iota(verts.begin(), verts.end(), 2);
        shuffle(verts.begin(), verts.end());
        verts.resize(m);
        int maxW = rnd.next(0, 1) ? 1 : rnd.next(2, 20);
        for (int j = 0; j < m; ++j) {
            days.push_back(rnd.next(1, k));
            weights.push_back(rnd.next(1, maxW));
        }
    } else if (mode == 2) {
        n = rnd.next(3, 12);
        k = rnd.next(1, 15);
        parent.resize(n + 1);
        vector<int> deg(n + 1, 0);
        for (int i = 2; i <= n; ++i) {
            parent[i] = rnd.wnext(i - 1, -2) + 1;
            deg[parent[i]]++;
        }
        vector<int> leaves;
        for (int i = 2; i <= n; ++i) {
            if (deg[i] == 0) leaves.push_back(i);
        }
        if (rnd.next(0, 1) && !leaves.empty()) {
            shuffle(leaves.begin(), leaves.end());
            m = rnd.next(1, (int)leaves.size());
            verts.assign(leaves.begin(), leaves.begin() + m);
        } else {
            verts.resize(n - 1);
            iota(verts.begin(), verts.end(), 2);
            shuffle(verts.begin(), verts.end());
            m = rnd.next(1, n - 1);
            verts.resize(m);
        }
        int maxW = rnd.next(1, 25);
        for (int j = 0; j < m; ++j) {
            days.push_back(rnd.next(1, k));
            weights.push_back(rnd.next(1, maxW));
        }
    } else if (mode == 3) {
        n = rnd.next(3, 12);
        m = rnd.next(max(1, (n - 1) / 2), n - 1);
        k = rnd.next(1, 3);
        parent.resize(n + 1);
        for (int i = 2; i <= n; ++i) {
            parent[i] = rnd.next(1, i - 1);
        }
        verts.resize(n - 1);
        iota(verts.begin(), verts.end(), 2);
        shuffle(verts.begin(), verts.end());
        verts.resize(m);
        int maxW = rnd.next(1, 15);
        for (int j = 0; j < m; ++j) {
            days.push_back(rnd.next(1, k));
            weights.push_back(rnd.next(1, maxW));
        }
    } else {
        n = rnd.next(2, 10);
        m = rnd.next(1, n - 1);
        k = rnd.next(1, 100000);
        parent.resize(n + 1);
        for (int i = 2; i <= n; ++i) {
            parent[i] = rnd.next(1, i - 1);
        }
        verts.resize(n - 1);
        iota(verts.begin(), verts.end(), 2);
        shuffle(verts.begin(), verts.end());
        verts.resize(m);
        for (int j = 0; j < m; ++j) {
            days.push_back(rnd.next(1, k));
            weights.push_back(rnd.next(0, 1) ? rnd.next(1, 1000000000) : rnd.next(900000000, 1000000000));
        }
    }

    println(n, m, k);
    for (int i = 2; i <= n; ++i) {
        println(parent[i]);
    }
    for (int j = 0; j < m; ++j) {
        println(verts[j], days[j], weights[j]);
    }
    return 0;
}

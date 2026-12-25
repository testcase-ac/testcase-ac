#include "testlib.h"
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 4);
    int n;
    vector<int> a;

    if (mode == 0) {
        n = rnd.next(1, 18);
        a.resize(n);
        iota(a.begin(), a.end(), 1);
        shuffle(a.begin(), a.end());
    } else if (mode == 1) {
        n = rnd.next(2, 20);
        a.resize(n);
        iota(a.begin(), a.end(), 1);
        if (rnd.next(0, 1)) reverse(a.begin(), a.end());
        int ops = rnd.next(0, n / 2);
        for (int k = 0; k < ops; ++k) {
            int i = rnd.next(0, n - 1);
            int j = rnd.next(0, n - 1);
            swap(a[i], a[j]);
        }
    } else if (mode == 2) {
        n = rnd.next(3, 20);
        a.resize(n);
        iota(a.begin(), a.end(), 1);
        bool reverseWhole = rnd.next(0, 1);
        int pos = 0;
        while (pos < n) {
            int len = rnd.next(1, min(4, n - pos));
            reverse(a.begin() + pos, a.begin() + pos + len);
            pos += len;
        }
        if (reverseWhole) reverse(a.begin(), a.end());
    } else if (mode == 3) {
        n = rnd.next(4, 20);
        int chains = rnd.next(2, min(4, n));
        vector<vector<int>> buckets(chains);
        for (int v = 1; v <= n; ++v) {
            buckets[rnd.next(0, chains - 1)].push_back(v);
        }
        vector<int> ptr(chains, 0);
        while ((int)a.size() < n) {
            int c = rnd.next(0, chains - 1);
            if (ptr[c] < (int)buckets[c].size()) {
                a.push_back(buckets[c][ptr[c]++]);
            }
        }
    } else {
        n = rnd.next(1, 6);
        a.resize(n);
        iota(a.begin(), a.end(), 1);
        shuffle(a.begin(), a.end());
    }

    println(n);
    println(a);
    return 0;
}

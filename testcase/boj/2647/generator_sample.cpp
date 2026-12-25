#include "testlib.h"
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int n = (rnd.next(0, 4) == 0) ? rnd.next(11, 20) : rnd.next(1, 10);
    string s;

    if (mode == 0) {
        // Uniformly shuffled balanced binary string
        s = string(n, '0') + string(n, '1');
        shuffle(s.begin(), s.end());
    } else if (mode == 1) {
        // Concatenated balanced blocks (e.g., clustered runs like 111000111000)
        int rem = n;
        while (rem > 0) {
            int k = rnd.next(1, min(rem, 4));
            char first = rnd.next(0, 1) ? '1' : '0';
            char second = (first == '1') ? '0' : '1';
            s.append(k, first);
            s.append(k, second);
            rem -= k;
        }
        int swaps = rnd.next(0, max(0, n / 3));
        for (int i = 0; i < swaps; ++i) {
            int a = rnd.next(0, 2 * n - 1);
            int b = rnd.next(0, 2 * n - 1);
            swap(s[a], s[b]);
        }
    } else if (mode == 2) {
        // Mostly alternating with a few random swaps
        char first = rnd.next(0, 1) ? '1' : '0';
        char second = (first == '1') ? '0' : '1';
        for (int i = 0; i < n; ++i) {
            s.push_back(first);
            s.push_back(second);
        }
        int swaps = rnd.next(0, n);
        for (int i = 0; i < swaps; ++i) {
            int a = rnd.next(0, 2 * n - 1);
            int b = rnd.next(0, 2 * n - 1);
            swap(s[a], s[b]);
        }
    } else {
        // Deep nesting with optional perturbations
        char first = rnd.next(0, 1) ? '1' : '0';
        char second = (first == '1') ? '0' : '1';
        s = string(n, first) + string(n, second);
        int swaps = rnd.next(0, max(0, n / 2));
        for (int i = 0; i < swaps; ++i) {
            int a = rnd.next(0, 2 * n - 1);
            int b = rnd.next(0, 2 * n - 1);
            swap(s[a], s[b]);
        }
    }

    println(2 * n);
    println(s);
    return 0;
}

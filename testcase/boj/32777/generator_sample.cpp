#include "testlib.h"
#include <utility>
#include <vector>
using namespace std;

static pair<int, int> randomDistinctPair() {
    int a = rnd.next(201, 243);
    int b = rnd.next(201, 242);
    if (b >= a) ++b;
    return {a, b};
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int mode = rnd.next(0, 3);
    int q = 2;
    vector<pair<int, int>> queries;

    if (mode == 0) {
        q = rnd.next(2, 8);
        for (int i = 0; i < q; ++i) {
            queries.push_back(randomDistinctPair());
        }
    } else if (mode == 1) {
        q = rnd.next(2, 12);
        const int edgeStations[] = {201, 202, 203, 222, 241, 242, 243};
        for (int i = 0; i < q; ++i) {
            int a = edgeStations[rnd.next(0, 6)];
            int b = edgeStations[rnd.next(0, 6)];
            while (b == a) b = edgeStations[rnd.next(0, 6)];
            queries.emplace_back(a, b);
        }
    } else if (mode == 2) {
        q = rnd.next(2, 12);
        for (int i = 0; i < q; ++i) {
            int a = rnd.next(201, 243);
            int step = rnd.next(0, 1) ? 21 : 22;
            int b = 201 + ((a - 201) + step) % 43;
            queries.emplace_back(a, b);
        }
    } else {
        q = rnd.next(15, 40);
        for (int i = 0; i < q; ++i) {
            int kind = rnd.next(0, 2);
            if (kind == 0) {
                int a = rnd.next(201, 243);
                int step = rnd.next(0, 1) ? 1 : 42;
                int b = 201 + ((a - 201) + step) % 43;
                queries.emplace_back(a, b);
            } else if (kind == 1) {
                int a = rnd.next(201, 243);
                int step = rnd.next(0, 1) ? 21 : 22;
                int b = 201 + ((a - 201) + step) % 43;
                queries.emplace_back(a, b);
            } else {
                queries.push_back(randomDistinctPair());
            }
        }
    }

    println(q);
    for (const auto& [a, b] : queries) {
        println(a, b);
    }

    return 0;
}

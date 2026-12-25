#include "testlib.h"

#include <algorithm>
#include <cstdint>
#include <vector>

using namespace std;

const int MIN_V = 71;
const int MAX_V = 999;
const int MIN_E = 1501;
const int MAX_E = 999999;
const int MAX_INTEGERS = 3004;
const int COUNTER_LIMIT = 1000000;

static_assert(MAX_V <= 1024, "bitmask width assumes MAX_V <= 1024");

struct EvalResult {
    int v;
    int e;
    int chromatic;
    int counter;
};

struct BacktrackSimulator {
    int v;
    const vector<vector<int>>& adj;
    vector<int> color;
    int counter = 0;
    bool found = false;

    BacktrackSimulator(int vertices, const vector<vector<int>>& adjacency)
        : v(vertices), adj(adjacency), color(vertices, -1) {}

    void dfs(int u, int x) {
        ++counter;
        if (counter > COUNTER_LIMIT) {
            return;
        }
        if (u == v - 1) {
            found = true;
            return;
        }

        uint64_t used[16] = {};
        for (int neighbor : adj[u + 1]) {
            ++counter;
            if (counter > COUNTER_LIMIT) {
                return;
            }
            int c = color[neighbor];
            if (c != -1) {
                used[c >> 6] |= (1ULL << (c & 63));
            }
        }

        for (int c = 0; c < x; ++c) {
            if ((used[c >> 6] & (1ULL << (c & 63))) == 0) {
                color[u + 1] = c;
                dfs(u + 1, x);
                if (found || counter > COUNTER_LIMIT) {
                    return;
                }
                color[u + 1] = -1;
            }
        }
    }

    int run() {
        for (int x = 2; x <= v; ++x) {
            fill(color.begin(), color.end(), -1);
            color[0] = 0;
            dfs(0, x);
            if (found) {
                return x;
            }
            if (counter > COUNTER_LIMIT) {
                return -1;
            }
        }
        return -1;
    }
};

EvalResult validateAndRun(InStream& stream) {
    int v = stream.readInt(MIN_V, MAX_V, "V");
    int e = stream.readInt(MIN_E, MAX_E, "E");

    long long totalIntegers = 2LL + 2LL * e;
    if (totalIntegers > MAX_INTEGERS) {
        stream.quitf(
            _wa,
            "too many integers: 2 + 2 * %d = %lld exceeds limit %d",
            e,
            totalIntegers,
            MAX_INTEGERS);
    }

    vector<vector<int>> adj(v);
    vector<uint8_t> seenEdge(static_cast<size_t>(v) * static_cast<size_t>(v), 0);

    for (int i = 0; i < e; ++i) {
        int a = stream.readInt(0, v - 1, format("a[%d]", i + 1));
        int b = stream.readInt(0, v - 1, format("b[%d]", i + 1));
        if (a == b) {
            stream.quitf(_wa, "self-loop at edge %d: (%d, %d)", i + 1, a, b);
        }
        int u = min(a, b);
        int w = max(a, b);
        size_t key = static_cast<size_t>(u) * static_cast<size_t>(v) + static_cast<size_t>(w);
        if (seenEdge[key]) {
            stream.quitf(_wa, "duplicate undirected edge (%d, %d) at edge %d", u, w, i + 1);
        }
        seenEdge[key] = 1;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    if (!stream.seekEof()) {
        stream.quitf(_wa, "extra output after %d edges", e);
    }

    BacktrackSimulator sim(v, adj);
    int chromatic = sim.run();
    if (!sim.found || sim.counter > COUNTER_LIMIT) {
        stream.quitf(
            _wa,
            "RecursiveBacktracking exceeded counter limit %d (TLE)",
            COUNTER_LIMIT);
    }

    return {v, e, chromatic, sim.counter};
}

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    validateAndRun(ans);
    EvalResult participant = validateAndRun(ouf);

    quitf(
        _ok,
        "valid graph (V=%d, E=%d, X=%d, counter=%d)",
        participant.v,
        participant.e,
        participant.chromatic,
        participant.counter);
}

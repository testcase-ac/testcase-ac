#include "testlib.h"
#include <algorithm>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

static vector<int> splitBounded(int total, int parts, int lo, int hi) {
    vector<int> res(parts);
    int rem = total;
    for (int i = 0; i < parts; ++i) {
        int left = parts - i - 1;
        int minCur = max(lo, rem - left * hi);
        int maxCur = min(hi, rem - left * lo);
        res[i] = rnd.next(minCur, maxCur);
        rem -= res[i];
    }
    return res;
}

static void addPath(const vector<int>& nodes, const vector<int>& costs,
                    const vector<int>& times, set<pair<int, int>>& used,
                    vector<tuple<int, int, int, int>>& edges) {
    for (size_t i = 0; i + 1 < nodes.size(); ++i) {
        int u = nodes[i], v = nodes[i + 1];
        used.insert({u, v});
        edges.emplace_back(u, v, costs[i], times[i]);
    }
}

static void generateRandom(int& N, int& M, vector<tuple<int, int, int, int>>& edges) {
    N = rnd.next(2, 10);
    if (rnd.next(0, 19) == 0) {
        M = 0;
        return;
    }
    M = rnd.next(10, 100);
    int maxEdges = N * (N - 1);
    int maxK = min(maxEdges, 25);
    int minK = min(maxK, N);
    int K = rnd.next(minK, maxK);

    vector<pair<int, int>> cand;
    for (int u = 1; u <= N; ++u) {
        for (int v = 1; v <= N; ++v) {
            if (u != v) cand.emplace_back(u, v);
        }
    }
    shuffle(cand.begin(), cand.end());
    cand.resize(K);

    // Keep most edge costs modest relative to M so multi-edge paths stay feasible.
    int costCap = rnd.next(0, 3) == 0 ? M : rnd.next(max(1, M / 6), max(1, M / 2));
    bool negCorr = rnd.next(0, 1) == 0;
    int ct = rnd.next(-2, 1);
    int tt = rnd.next(-2, 2);

    for (auto& p : cand) {
        int c = rnd.wnext(costCap, ct) + 1;
        int d;
        if (negCorr) {
            double frac = static_cast<double>(c - 1) / max(1, costCap);
            int target = max(1, min(1000, static_cast<int>((1.0 - frac) * 900) + 50));
            int lo = max(1, target - 200);
            int hi = min(1000, target + 200);
            d = rnd.next(lo, hi);
        } else {
            d = rnd.wnext(1000, tt) + 1;
        }
        edges.emplace_back(p.first, p.second, c, d);
    }
}

static void generateTradeoff(bool dualMode, int& N, int& M,
                             vector<tuple<int, int, int, int>>& edges) {
    N = rnd.next(4, 10);
    M = rnd.next(10, 100);

    vector<int> mid;
    for (int i = 2; i < N; ++i) mid.push_back(i);
    shuffle(mid.begin(), mid.end());

    int idx = 0;
    int junction = mid[idx++];
    int remNodes = static_cast<int>(mid.size()) - 1;

    int cheapExtra = rnd.next(1, min(2, remNodes));
    remNodes -= cheapExtra;
    int fastExtra = (remNodes > 0 && rnd.next(0, 1) == 0) ? 1 : 0;
    remNodes -= fastExtra;
    int tailExtra = (remNodes > 0 && rnd.next(0, 1) == 0) ? 1 : 0;
    remNodes -= tailExtra;

    vector<int> cheapNodes = {1};
    for (int i = 0; i < cheapExtra; ++i) cheapNodes.push_back(mid[idx++]);
    cheapNodes.push_back(junction);

    vector<int> fastNodes = {1};
    for (int i = 0; i < fastExtra; ++i) fastNodes.push_back(mid[idx++]);
    fastNodes.push_back(junction);

    vector<int> tailNodes = {junction};
    for (int i = 0; i < tailExtra; ++i) tailNodes.push_back(mid[idx++]);
    tailNodes.push_back(N);

    vector<int> unusedNodes(mid.begin() + idx, mid.end());

    int cheapLen = cheapExtra + 1;
    int fastLen = fastExtra + 1;
    int tailLen = tailExtra + 1;

    int cheapCost, fastCost, tailCost;
    if (!dualMode) {
        // Fast path fits within M at junction, but fastCost + tailCost > M.
        // Cheap path fits with the tail, so pruning it at junction breaks 1D time Dijkstra.
        int minTail = max(tailLen, M / 3);
        int maxTail = M - cheapLen;
        if (minTail > maxTail) minTail = tailLen;
        tailCost = rnd.next(minTail, maxTail);

        int remBudget = M - tailCost;
        if (rnd.next(0, 2) == 0) {
            cheapCost = remBudget;  // exact budget boundary
        } else {
            cheapCost = rnd.next(cheapLen, remBudget);
        }
        fastCost = rnd.next(max(fastLen, remBudget + 1), M);
    } else {
        // Both paths fit with the tail, but the cheaper path is slower.
        // Catches 1D min-cost Dijkstra ignoring time.
        int maxTail = M - max(cheapLen + 1, fastLen + 1);
        tailCost = rnd.next(tailLen, max(tailLen, maxTail));
        int remBudget = M - tailCost;
        cheapCost = rnd.next(cheapLen, remBudget - 1);
        fastCost = rnd.next(max(fastLen, cheapCost + 1), remBudget);
    }

    int fastTime = rnd.next(fastLen, fastLen * 150);
    vector<int> fastD = splitBounded(fastTime, fastLen, 1, 1000);

    int cheapTime;
    vector<int> cheapD;
    if (fastLen == cheapLen) {
        // Ensure fast's intermediate node is popped strictly before cheap's.
        int c0 = rnd.next(fastD[0] + 1, min(600, fastD[0] + 250));
        int c1Min = max(1, fastTime + 1 - c0);
        int c1Max = min(800, max(c1Min, fastTime + 250 - c0));
        int c1 = rnd.next(c1Min, c1Max);
        cheapD = {c0, c1};
        cheapTime = c0 + c1;
    } else {
        int loCheap = max(cheapLen, fastTime + 1);
        cheapTime = rnd.next(loCheap, min(600, loCheap + 300));
        cheapD = splitBounded(cheapTime, cheapLen, 1, 1000);
    }

    int tailTime = rnd.next(tailLen, min(300, tailLen * 200));
    vector<int> tailD = splitBounded(tailTime, tailLen, 1, 1000);

    set<pair<int, int>> used;
    addPath(fastNodes, splitBounded(fastCost, fastLen, 1, M), fastD, used, edges);
    addPath(cheapNodes, splitBounded(cheapCost, cheapLen, 1, M), cheapD, used, edges);
    addPath(tailNodes, splitBounded(tailCost, tailLen, 1, M), tailD, used, edges);

    // Optionally add a slower valid direct fallback 1 -> N so the wrong answer is suboptimal.
    int optTime = (dualMode ? fastTime : cheapTime) + tailTime;
    if (optTime < 1000 && rnd.next(0, 1) == 0 && !used.count({1, N})) {
        int c = rnd.next(1, M);
        int d = rnd.next(optTime + 1, 1000);
        used.insert({1, N});
        edges.emplace_back(1, N, c, d);
    }

    // Add reverse edges and dead-end/unused-node edges for graph realism and cycles
    // without creating a shortcut that bypasses the tradeoff at junction.
    vector<pair<int, int>> extraCand;
    for (auto& e : edges) {
        int u = get<0>(e), v = get<1>(e);
        if (!used.count({v, u})) extraCand.emplace_back(v, u);
    }
    for (int u = 1; u <= N; ++u) {
        for (int v : unusedNodes) {
            if (u != v && !used.count({u, v})) extraCand.emplace_back(u, v);
        }
    }
    shuffle(extraCand.begin(), extraCand.end());
    int maxExtra = min(static_cast<int>(extraCand.size()), max(0, 25 - static_cast<int>(edges.size())));
    int numExtra = rnd.next(0, min(maxExtra, 6));
    for (int i = 0; i < numExtra; ++i) {
        int u = extraCand[i].first, v = extraCand[i].second;
        if (used.count({u, v})) continue;
        used.insert({u, v});
        edges.emplace_back(u, v, rnd.next(1, M), rnd.next(1, 1000));
    }

    shuffle(edges.begin(), edges.end());
}

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);

    int N = 2, M = 0;
    vector<tuple<int, int, int, int>> edges;
    int mode = rnd.next(0, 99);
    if (mode < 35) {
        generateRandom(N, M, edges);
    } else if (mode < 85) {
        generateTradeoff(false, N, M, edges);
    } else {
        generateTradeoff(true, N, M, edges);
    }

    println(1);
    println(N, M, static_cast<int>(edges.size()));
    for (auto& e : edges) {
        println(get<0>(e), get<1>(e), get<2>(e), get<3>(e));
    }
    return 0;
}

#include "testlib.h"
#include <algorithm>
#include <cmath>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

namespace {

int clampCoord(int v) {
    return max(0, min(5000, v));
}

int intSqrtCeil(long long d2) {
    int r = max(0, static_cast<int>(sqrt(static_cast<double>(d2))));
    while (1LL * r * r < d2) r++;
    while (r > 0 && 1LL * (r - 1) * (r - 1) >= d2) r--;
    return r;
}

vector<tuple<int, int, int>> genCompactRandom(int N) {
    int S = rnd.next(2, 15);
    int ox = (rnd.next(10) < 7) ? 0 : rnd.next(0, 5000 - S);
    int oy = (rnd.next(10) < 7) ? 0 : rnd.next(0, 5000 - S);
    int Rmax = rnd.next(0, max(1, (S * 2) / 3));
    vector<tuple<int, int, int>> circles;
    circles.reserve(N);
    for (int i = 0; i < N; i++) {
        int x = ox + rnd.next(0, S);
        int y = oy + rnd.next(0, S);
        int r = rnd.next(0, Rmax);
        circles.emplace_back(x, y, r);
    }
    return circles;
}

vector<tuple<int, int, int>> genClustered(int N) {
    static const double PI = acos(-1.0);
    int K = rnd.next(1, min(N, 3));
    int jitter = (rnd.next(5) == 0) ? 0 : rnd.next(1, 300);
    int Rbound = rnd.next(0, 1000);
    vector<int> sz(K, 1);
    for (int i = 0; i < N - K; i++)
        sz[rnd.next(0, K - 1)]++;

    vector<pair<int, int>> centers(K);
    for (int i = 0; i < K; i++) {
        double ang = 2.0 * PI * i / K;
        int cx = 2500 + static_cast<int>(2000.0 * cos(ang)) + rnd.next(-100, 100);
        int cy = 2500 + static_cast<int>(2000.0 * sin(ang)) + rnd.next(-100, 100);
        centers[i] = {clampCoord(cx), clampCoord(cy)};
    }

    vector<tuple<int, int, int>> circles;
    circles.reserve(N);
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < sz[i]; j++) {
            int x = clampCoord(centers[i].first + rnd.next(-jitter, jitter));
            int y = clampCoord(centers[i].second + rnd.next(-jitter, jitter));
            int r = rnd.next(0, Rbound);
            circles.emplace_back(x, y, r);
        }
    }
    return circles;
}

vector<tuple<int, int, int>> genNearBoundary(int N) {
    bool largeScale = (rnd.next(4) == 0);
    int baseMax = largeScale ? 5000 : 20;
    int stepMax = largeScale ? 500 : 8;
    int rInitMax = largeScale ? 500 : 4;

    vector<tuple<int, int, int>> circles;
    circles.reserve(N);

    int x0 = rnd.next(0, baseMax);
    int y0 = rnd.next(0, baseMax);
    int r0 = rnd.next(0, rInitMax);
    circles.emplace_back(x0, y0, r0);

    for (int i = 1; i < N; i++) {
        if (rnd.next(10) < 3) {
            int x = rnd.next(0, baseMax);
            int y = rnd.next(0, baseMax);
            int r = rnd.next(0, rInitMax);
            circles.emplace_back(x, y, r);
            continue;
        }

        auto [px, py, pr] = circles[rnd.next(0, static_cast<int>(circles.size()) - 1)];
        bool axisAligned = (rnd.next(5) == 0);
        int dx = 0, dy = 0;
        if (axisAligned) {
            int d = rnd.next(1, stepMax) * (rnd.next(2) ? 1 : -1);
            if (rnd.next(2)) dx = d;
            else dy = d;
        } else {
            dx = rnd.next(1, stepMax) * (rnd.next(2) ? 1 : -1);
            dy = rnd.next(1, stepMax) * (rnd.next(2) ? 1 : -1);
        }

        if (px + dx < 0 || px + dx > 5000) dx = -dx;
        if (py + dy < 0 || py + dy > 5000) dy = -dy;
        int nx = clampCoord(px + dx);
        int ny = clampCoord(py + dy);

        long long ddx = nx - px;
        long long ddy = ny - py;
        long long d2 = ddx * ddx + ddy * ddy;
        int dCeil = intSqrtCeil(d2);
        int targetSum = max(0, dCeil + rnd.next(-1, 1));
        int nr;
        if (targetSum >= pr) {
            nr = min(5000, targetSum - pr);
        } else {
            nr = rnd.next(0, min(5000, max(1, dCeil)));
        }
        circles.emplace_back(nx, ny, nr);
    }
    return circles;
}

vector<tuple<int, int, int>> genFullRange(int N) {
    int Rmax = (rnd.next(5) == 0) ? 5000 : rnd.next(0, 5000);
    vector<tuple<int, int, int>> circles;
    circles.reserve(N);
    for (int i = 0; i < N; i++) {
        int x = rnd.next(0, 5000);
        int y = rnd.next(0, 5000);
        int r = rnd.next(0, Rmax);
        circles.emplace_back(x, y, r);
    }
    return circles;
}

}  // namespace

int main(int argc, char* argv[]) {
    registerGen(argc, argv, 1);
    int T = rnd.next(1, 3);
    println(T);
    for (int t = 0; t < T; t++) {
        int N = (rnd.next(10) == 0) ? 1 : rnd.next(2, 10);
        int roll = rnd.next(100);
        vector<tuple<int, int, int>> circles;
        if (N == 1) {
            int maxCoord = (rnd.next(2) == 0) ? 20 : 5000;
            circles.emplace_back(rnd.next(0, maxCoord), rnd.next(0, maxCoord), rnd.next(0, maxCoord));
        } else if (roll < 45) {
            circles = genCompactRandom(N);
        } else if (roll < 70) {
            circles = genClustered(N);
        } else if (roll < 90) {
            circles = genNearBoundary(N);
        } else {
            circles = genFullRange(N);
        }

        shuffle(circles.begin(), circles.end());
        println(N);
        for (const auto& [x, y, r] : circles) {
            println(x, y, r);
        }
    }
    return 0;
}

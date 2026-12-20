#include <bits/stdc++.h>
using namespace std;
#define int long long
int R, C, H, hor[1001][1001], ver[1001][1001], dist[1001][1001];

struct elem {
    int r, c, w;
    bool operator<(const elem &o) const {
        return w > o.w;
    }
};
tuple<int, int, int> get_wall(int r, int c, int dir) {
    if(dir == 0) {
        return {r - 1, c, hor[r][c]};
    } else if(dir == 1) {
        return {r, c + 1, ver[r][c + 1]};
    } else if(dir == 2) {
        return {r + 1, c, hor[r + 1][c]};
    } else {
        return {r, c - 1, ver[r][c]};
    }
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> R >> C >> H;
    for(int r = 0; r <= R; r++) {
        for(int c = 0; c < C; c++) {
            cin >> hor[r][c];
        }
    }

    for(int r = 0; r < R; r++) {
        for(int c = 0; c <= C; c++) {
            cin >> ver[r][c];
        }
    }
    for(int r = 0; r < R; r++) {
        for(int c = 0; c < C; c++) {
            dist[r][c] = H;
        }
    }
    priority_queue<elem> pq;
    auto set_dist = [&](int r, int c, int w) {
        if(w != -1 && dist[r][c] > w) {
            // printf("set at %d %d %d\n", r, c, w);
            dist[r][c] = w;
            pq.push({r, c, w});
        }
    };
    for(int i = 0; i < C; i++) {
        set_dist(0, i, hor[0][i]);
        set_dist(R - 1, i, hor[R][i]);
    }
    for(int i = 0; i < R; i++) {
        set_dist(i, 0, ver[i][0]);
        set_dist(i, C - 1, ver[i][C]);
    }
    // printf("-----\n");
    while(!pq.empty()) {
        auto [r, c, w] = pq.top();
        // printf("from %d %d %d\n", r, c, w);
        pq.pop();

        for(int dir = 0; dir < 4; dir++) {
            auto [tr, tc, tw] = get_wall(r, c, dir);
            if(tr < 0 || tr >= R || tc < 0 || tc >= C || tw == -1) {
                continue;
            }
            set_dist(tr, tc, max(w, tw));
        }
    }
    int sum = 0;
    for(int i = 0; i < R; i++) {
        for(int j = 0; j < C; j++) {
            sum += dist[i][j];
        }
    }
    cout << sum << endl;
}

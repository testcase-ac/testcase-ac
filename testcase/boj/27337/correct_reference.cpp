#include <bits/stdc++.h>
using namespace std;
int arr[500][500], sz[500][500];
#define pii pair<int, int>
pii par[500][500];
vector<pii> adj[500][500];
pii f(pii rc) {
    auto [r, c] = rc;
    return par[r][c] == rc ? par[r][c] : par[r][c] = f(par[r][c]);
}
void join(pii a, pii b) {
    auto fa = f(a), fb = f(b);
    if(fa != fb) {
        par[fa.first][fa.second] = fb;
        sz[fb.first][fb.second] += sz[fa.first][fa.second];
    }
}

int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, 1, -1};
int R, C;
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> R >> C;
    for(int r=0; r<R; r++) {
        for(int c=0; c<C; c++) {
            cin >> arr[r][c];
            sz[r][c] = 1;
            par[r][c] = {r, c};
        }
    }

    for(int r=0; r<R; r++) {
        for(int c=0; c<C; c++) {
            if(c < C-1 && arr[r][c] == arr[r][c+1]) {
                join({r, c}, {r, c+1});
            }
            if(r < R-1 && arr[r][c] == arr[r+1][c]) {
                join({r, c}, {r+1, c});
            }
        }
    }
    int ans = 0;
    for(int r=0; r<R; r++) {
        for(int c=0; c<C; c++) {
            ans = max(ans, sz[r][c]);
            if(c < C-1 && arr[r][c] != arr[r][c+1]) {
                pii p1 = f({r, c}), p2 = f({r, c+1});
                adj[p1.first][p1.second].push_back(p2);
                adj[p2.first][p2.second].push_back(p1);
            }
            if(r < R-1 && arr[r][c] != arr[r+1][c]) {
                pii p1 = f({r, c}), p2 = f({r+1, c});
                adj[p1.first][p1.second].push_back(p2);
                adj[p2.first][p2.second].push_back(p1);
            }
        }
    }
    for(int r=0; r<R; r++) {
        for(int c=0; c<C; c++) {
            if(adj[r][c].empty()) continue;
            map<int, set<pii>> mp;
            //printf("at %d, %d: sz is %d\n", r, c, sz[r][c]);
            for(auto trc: adj[r][c]) {
                mp[arr[trc.first][trc.second]].insert(trc);
            }
            for(auto& [col, st]: mp) {
                int szsum = 0;
                for(auto [sr, sc]: st) {
                    szsum += sz[sr][sc];
                }
                ans = max(ans, szsum + sz[r][c]);
                //printf("  col %d is %d\n", col, szsum + sz[r][c]);
            }
        }
    }
    cout << ans;
}

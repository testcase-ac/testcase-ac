#include <bits/stdc++.h>
using namespace std;
int R, C, H, W, arr[3001][3001], acc[3001][3001];
bool solve(int t) {
    memset(acc, 0, sizeof acc);
    for(int i = 1; i <= R; i++) {
        for(int j = 1; j <= C; j++) {
            acc[i][j] = acc[i - 1][j] + acc[i][j - 1] - acc[i - 1][j - 1] + (arr[i][j] <= t ? 1 : 0);
        }
    }
    for(int i = H; i <= R; i++) {
        for(int j = W; j <= C; j++) {
            int val = acc[i][j] - acc[i - H][j] - acc[i][j - W] + acc[i - H][j - W];
            if(val >= (H * W + 1) / 2) {
                return true;
            }
        }
    }
    return false;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> R >> C >> H >> W;
    for(int i = 1; i <= R; i++) {
        for(int j = 1; j <= C; j++) {
            cin >> arr[i][j];
        }
    }
    int l = 1, r = R * C;
    while(l < r) {
        int m = (l + r) / 2;
        if(solve(m)) {
            r = m;
        } else {
            l = m + 1;
        }
    }
    cout << l;
}

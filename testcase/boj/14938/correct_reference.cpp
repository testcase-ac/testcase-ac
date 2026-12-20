#include <bits/stdc++.h>
using namespace std;

const int MX = 101;
int arr[MX], dp[MX][MX];
struct path {
    int u, w;
    bool operator<(const path& p) const {
        return w > p.w;
    }
};
vector<path> adj[MX];

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, M, R;
    cin >> N >> M >> R;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];

    // run floyd warshall
    memset(dp, 0x3f, sizeof(dp));
    for(int i = 1; i <= N; i++)
        dp[i][i] = 0;
    for(int i = 0; i < R; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        dp[u][v] = min(dp[u][v], w);
        dp[v][u] = min(dp[v][u], w);
    }
    for(int k = 1; k <= N; k++)
        for(int i = 1; i <= N; i++)
            for(int j = 1; j <= N; j++)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);

    int ans = 0;
    for(int i = 1; i <= N; i++) {
        int sm = 0;
        for(int j = 1; j <= N; j++) {
            if(dp[i][j] <= M) {
                sm += arr[j];
            }
        }
        ans = max(ans, sm);
    }
    cout << ans;
}

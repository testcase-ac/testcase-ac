#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> adj[300003];
int ans = 0, N;
int dfs(int i, int p) {
    int cnt = 1;
    for(int j: adj[i]) {
        if(j == p) continue;
        int c = dfs(j, i);
        ans += ((c * (c - 1)) / 2) + ((N - c) * c);
        cnt += c;
    }
    return cnt;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0);
    cout << ans;
}

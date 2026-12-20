#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    vector<int> v(N + 1);
    for(int i = 1; i <= N; i++) {
        cin >> v[i];
    }
    int ans = 0, anscnt = 0;
    for(int i = 1; i <= N; i++) {
        queue<int> q({i});
        vector<bool> seen(N + 1);
        seen[i] = true;
        int cnt = 0;
        while(!q.empty()) {
            int cur = q.front();
            q.pop();
            cnt++;
            if(seen[v[cur]]) {
                continue;
            }
            seen[v[cur]] = true;
            q.push(v[cur]);
        }
        if(cnt > anscnt) {
            anscnt = cnt;
            ans = i;
        }
    }
    cout << ans << '\n';
}

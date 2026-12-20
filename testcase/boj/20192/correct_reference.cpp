#include <bits/stdc++.h>
using namespace std;
int v[300005];
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> v[i];
    }
    int cnt = 1, inc = 1;
    for(int i = 2; i <= N; i++) {
        if(v[i] == v[i - 1]) continue;
        int inc2 = v[i] > v[i - 1];
        if(inc2 != inc) {
            cnt++;
            inc = inc2;
        }
    }
    int ans = 0;
    while(cnt >= 2) {
        cnt = (cnt + 1) / 2;
        ans++;
    }
    cout << ans;
}

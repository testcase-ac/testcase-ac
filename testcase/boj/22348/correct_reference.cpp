#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9+7;
int dp[450][50001];
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    dp[0][0] = 1;
    for(int t=1; t<450; t++) {
        for(int a=0; a<=50000; a++) {
            dp[t][a] = dp[t-1][a];
            if(a - t >= 0) {
                dp[t][a] += dp[t-1][a - t];
                dp[t][a] %= MOD;
            }
        }
    }
    for(int t=1; t<450; t++) {
        for(int a=1; a<=50000; a++) {
            dp[t][a] += dp[t][a-1];
            dp[t][a] %= MOD;
        }
    }


    int T;
    cin >> T;
    while(T--) {
        int A, B;
        cin >> A >> B;
        int ans = 0;
        for(int t=1; t<450; t++) {
            int al = t*(t+1)/2-B;
            if(al > A) continue;
            ans += dp[t][A] - (al >= 1 ? dp[t][al-1] : 0) + MOD;
            ans %= MOD;
            //printf("ans at t = %d is %d\n", t, ans);
        }
        ans %= MOD;
        cout << ans << '\n';
    }
}

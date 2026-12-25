#include <bits/stdc++.h>
using namespace std;
#define rep(i, N) for(int i=0; i<N; i++)

const int MX = 300;
int arr[MX][MX];
int dp[MX][MX];
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int R, C;
    cin >> C >> R;
    rep(i, R) rep(j, C) cin >> arr[i][j];
    dp[0][0] = 1;
    rep(i, R) rep(j, C) {
        if(arr[i][j] == 0) continue;
        if(i && dp[i-1][j]) dp[i][j] = 1;
        if(j && dp[i][j-1]) dp[i][j] = 1; 
    }
    cout << (dp[R-1][C-1] ? "Yes" : "No");

}

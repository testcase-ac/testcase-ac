#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MX = 200002;
vector<int> children[MX];
const int NEG_INF = -1e18;
int score[MX], dp[MX], dpmx[MX], dprm[MX], ans = NEG_INF;
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    for(int i=1; i<=N; i++) {
        int p;
        cin >> score[i] >> p;
        if(p != -1) {
            children[p].push_back(i);
        }
    }
    for(int i=N; i>=1; i--) {
        dp[i] = score[i];
        for(int c: children[i]) {
            dp[i] += max(0ll, dp[c]);
        }
        dpmx[i] = dp[i];
        for(int c: children[i]) {
            dpmx[i] = max(dpmx[i], dpmx[c]);
        }
        dprm[i] = NEG_INF;
        for(int c: children[i]) {
            if(dp[c] <= 0) {
                dprm[i] = max(dprm[i], dpmx[c]);
            } else {
                dprm[i] = max(dprm[i], dprm[c]);
            }
        }
        ans = max(ans, dp[i] + dprm[i]);
        if(children[i].size() >= 2) {
            vector<int> mxs;
            for(int c: children[i]) {
                mxs.push_back(dpmx[c]);
            }
            sort(mxs.begin(), mxs.end(), greater<int>());
            ans = max(ans, mxs[0] + mxs[1]);
        }
    }
    cout << ans;
}

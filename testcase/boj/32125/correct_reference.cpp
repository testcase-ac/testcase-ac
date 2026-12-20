#include <bits/stdc++.h>
using namespace std;
#define int long long
int solve() {
    int N, K;
    cin >> N >> K;
    vector<int> C(N+1), W(N+1), acc_c(N+1), acc_w(N+1);
    for(int i = 1; i <= N; i++) {
        cin >> C[i];
        if(C[i] == 2) {
            C[i] = -1;
        }
        acc_c[i] = acc_c[i-1] + C[i];
    }
    for(int i = 1; i <= N; i++) {
        cin >> W[i];
        acc_w[i] = acc_w[i-1] + (W[i] * C[i]);
        // printf("acc_w[%lld] = %lld\n", i, acc_w[i]);
    }
    vector<pair<int, int>> v = {{0,0}};
    for(int i=1; i<=N; i++) {
        // printf("at i = %lld, acc_c = %lld, acc_w = %lld\n", i, acc_c[i], acc_w[i]);
        v.push_back({acc_c[i], acc_w[i]});
    }
    sort(v.begin(), v.end());
    int ans = 0;
    vector<int> tmp;
    for(int i=0, j=0; i<v.size(); i=j) {
        tmp.clear();
        while(j<v.size() && v[j].first == v[i].first) {
            tmp.push_back(v[j].second);
            j++;
        }
        // printf("at first fst = %lld\n", v[i].first);
        for(int k=0; k<tmp.size(); k++) {
            auto idx = upper_bound(tmp.begin(), tmp.end(), tmp[k]+K) - tmp.begin();
            // printf("k = %lld, val is %lld. lb index = %lld\n", k, tmp[k], idx);
            int cnt = idx - k - 1; 
            ans += cnt;
        }
    }
    return ans;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while(T--) {
        cout << solve() << '\n';
    }
}

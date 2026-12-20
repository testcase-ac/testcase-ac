#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 1e5+2;
vector<int> children[MX];
int skills[MX];
vector<int> lens;
int dfs(int u) {
    // printf("enter u = %lld\n", u);
    if(children[u].empty()) {
        return 0;
    }
    vector<int> sub;
    for(auto v : children[u]) {
        int res = dfs(v);
        if(res > 0) {
            sub.push_back(res);
        }
    }
    if(sub.empty()) {
        return 1;
    }
    sort(sub.begin(), sub.end(), greater<int>());
    lens.insert(lens.end(), sub.begin()+1, sub.end());
    // printf("at u = %lld, inserted: ", u);
    // for(int i=1; i<sub.size(); i++) printf("%lld ", sub[i]);
    // printf("\n");
    return sub[0]+1;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, K;
    cin >> N >> K;
    for(int i=0; i<K; i++) {
        cin >> skills[i];
    }
    sort(skills, skills+K, greater<int>());
    int ans = accumulate(skills, skills+K, 0LL);
    for(int i=1; i<N; i++) {
        int p;
        cin >> p;
        children[p].push_back(i);
    }
    int res = dfs(0);
    lens.push_back(res-1);
    sort(lens.begin(), lens.end(), greater<int>());
    for(int i=0; i<min(K, (int)lens.size()); i++) {
        // printf("len is %lld, skills is %lld\n", lens[i], skills[i]);
        ans += lens[i] * skills[i];
    }
    cout << ans;
}

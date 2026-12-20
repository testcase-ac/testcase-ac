#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    vector<int> A(N + 1), seen(N + 2);
    vector<vector<int>> buk(N + 1);
    int p_cur = 1, p_nxt = 2;
    for(int i = 1; i <= N; i++) {
        cin >> A[i];
        buk[A[i]].push_back(i);
    }
    set<pair<int, int>> cnt_set;
    for(int i = 1; i <= N; i++) {
        sort(buk[i].begin(), buk[i].end(), greater<int>());
        cnt_set.insert({buk[i].size(), i});
    }
    vector<int> ans;
    auto add = [&](int a) {
        int t = buk[a].back();
        cnt_set.erase({buk[a].size(), a});
        seen[t] = 1;
        buk[a].pop_back();
        ans.push_back(t);
        cnt_set.insert({buk[a].size(), a});
    };
    for(int len = N; len; len--) {
        auto [sz, a] = *cnt_set.rbegin();
        if(sz > (len + 1) / 2) {
            return !(cout << "-1");
        }
        if(len % 2 == 1 && sz == (len + 1) / 2) {
            add(a);
        } else {
            while(seen[p_cur]) p_cur++;
            while(p_nxt <= p_cur || A[p_nxt] == A[p_cur] || seen[p_nxt]) {
                p_nxt++;
            }
            if(ans.size() && A[ans.back()] == A[p_cur]) {
                add(A[p_nxt]);
            } else {
                add(A[p_cur]);
            }
        }
    }
    for(int i = 0; i < N; i++) {
        cout << ans[i] << ' ';
    }
}

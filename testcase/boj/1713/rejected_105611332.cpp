#include <set>
#include <iostream>

using namespace std;

int cnt[101];
signed main() {
    int N, Q;
    cin >> N >> Q;
    set<int> st;
    while(Q--) {
        int t;
        cin >> t;
        if(st.size() < N) {
            st.insert(t);
        } else if(st.count(t) == 0) {
            int rep = 0, rep_cnt = 10000;
            for(int cand: st) {
                if(cnt[cand] < rep_cnt) {
                    rep_cnt = cnt[cand];
                    rep = cand;
                }
            }
            st.erase(rep);
            cnt[rep] = 0;
            st.insert(t);
        }
        cnt[t]++;
    }
    for(auto t: st) cout << t << ' ';
}

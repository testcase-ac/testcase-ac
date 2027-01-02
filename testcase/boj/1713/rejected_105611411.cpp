#include <set>
#include <iostream>

using namespace std;

int cnt[101], st_time[101];
signed main() {
    int N, Q;
    cin >> N >> Q;
    set<int> st;
    for(int i=0; i<Q; i++) {
        int t;
        cin >> t;
        if(st.size() < N) {
            st.insert(t);
            st_time[t] = i;
        } else if(st.count(t) == 0) {
            int rep = 0, rep_cnt = 10000, rep_time = 10000;
            for(int cand: st) {
                if(cnt[cand] < rep_cnt || (cnt[cand] == rep_cnt && st_time[cand] < rep_time)) {
                    rep_cnt = cnt[cand];
                    rep_time = st_time[cand];
                    rep = cand;
                }
            }
            st.erase(rep);
            cnt[rep] = 0;
            st_time[rep] = 0;
            st.insert(t);
            st_time[t] = i;
        }
        cnt[t]++;
    }
    for(auto t: st) cout << t << ' ';
}

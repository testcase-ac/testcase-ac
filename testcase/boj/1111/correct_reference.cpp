#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    vector<int> v(N);
    for(int i=0; i<N; i++) {
        cin >> v[i];
    }
    if(N <= 1) {
        cout << "A";
        return 0;
    }
    vector<int> ans;
    for(int a=-500; a<=500; a++) {
        int b = v[1] - v[0] * a;
        bool ok = 1;
        for(int i=1; i<N; i++) {
            if(v[i] != v[i-1] * a + b) {
                ok = 0;
                break;
            }
        }
        if(ok) {
            //printf("at a = %lld, b = %lld, res = %lld\n", a, b, v[N-1] * a + b);
            ans.push_back(v[N-1] * a + b);
        }
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    if(ans.size() == 1) {
        cout << ans[0];
    } else if(ans.size() == 0) {
        cout << "B";
    } else {
        cout << "A";
    }
}

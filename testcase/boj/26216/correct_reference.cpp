#include <bits/stdc++.h>
using namespace std;
#define int long long
#ifdef ONLINE_JUDGE
    #define printf(format, ...) ((void)0)
#endif
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int K, H, Q;
    cin >> K >> H >> Q;
    auto translate = [&](int t) {
        vector<int> res;
        for(int i=0; i<H; i++) {
            res.push_back(t % (K+1));
            t /= (K+1);
        }
        reverse(res.begin(), res.end());
        return make_pair(res, !t);
    }; 
    while(Q--) {
        int a, b;
        cin >> a >> b;
        auto [va, oka] = translate(a);
        auto [vb, okb] = translate(b);
        if(!oka || !okb) {
            cout << "-1\n";
            continue;
        }
        if(a == b) {
            cout << "0\n";
            continue;
        }
        int ca = 0, ta = 0, tb = 0;;

        for(int i=H-1; i>=0; i--) {
            if(va[i] == 0) {
                ta++;
            } else break;
        }
        for(int i=H-1; i>=0; i--) {
            if(vb[i] == 0) {
                tb++;
            } else break;
        }
        for(int i=0; i<H; i++) {
            if(i + ta + 1 >= H || i + tb + 1 >= H)
                break;
            if(va[i] == vb[i]) {
                ca++;
            } else break;

        }
        int dist = 2*H - ta - tb - ca * 2;
        cout << dist << '\n';
    }
}

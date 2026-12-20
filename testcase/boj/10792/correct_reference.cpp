#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, W;
    double U, V, T1, T2;
    cin >> N >> W >> U >> V >> T1 >> T2;
    vector<pair<double, int>> v;
    for(int i = 0; i < N; i++) {
        char c;
        int m;
        cin >> c >> m;
        while(m--) {
            int l, p;
            cin >> l >> p;
            if(c == 'E')
                p *= -1;
            double st = p / U - (W / V) * (1 + i);
            double ed = (p + l) / U - (W / V) * i;
            if(st <= T2 && ed >= T1) {
                v.emplace_back(st, 1);
                v.emplace_back(ed, -1);
            }
        }
    }
    sort(v.begin(), v.end());
    double ans = 0;
    int cnt = 0;
    for(int i = 0; i < v.size(); i++) {
        auto [t, c] = v[i];
        cnt += c;
        if(cnt == 0 && i + 1 < v.size()) {
            ans = max(ans, v[i + 1].first - t);
        }
    }
    if(v.size()) {
        ans = max(ans, v[0].first - T1);
        ans = max(ans, T2 - v.back().first);
    } else {
        ans = T2 - T1;
    }

    cout << fixed << setprecision(8) << ans << '\n';
}

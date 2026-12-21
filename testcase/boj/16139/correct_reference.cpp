#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    string s;
    cin >> s;
    vector<vector<int>> acc(s.size() + 1, vector<int>(26));
    for(int i = 1; i <= s.size(); i++) {
        acc[i] = acc[i - 1];
        acc[i][s[i - 1] - 'a']++;
    }
    int Q;
    cin >> Q;
    while(Q--) {
        char c;
        int l, r;
        cin >> c >> l >> r;
        int cnt = acc[r + 1][c - 'a'] - acc[l][c - 'a'];
        cout << cnt << '\n';
    }
}

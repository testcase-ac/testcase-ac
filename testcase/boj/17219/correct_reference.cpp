#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    map<string, string> mp;
    for(int i = 0; i < n; i++) {
        string a, b;
        cin >> a >> b;
        mp[a] = b;
    }
    for(int i = 0; i < m; i++) {
        string a;
        cin >> a;
        cout << mp[a] << '\n';
    }
}

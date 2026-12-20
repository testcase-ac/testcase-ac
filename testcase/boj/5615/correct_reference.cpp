#include <bits/stdc++.h>
using namespace std;
#define int long long
// Credit: https://github.com/encrypted-def/BOJ/blob/master/5615.cpp
int mul(int x, int y, int m) {
    return (int)((__int128)x * y % m);
}
int lpow(int x, int y, int m) {
    int r = 1;
    x %= m;
    while(y) {
        if(y & 1) r = mul(r, x, m);
        x = mul(x, x, m);
        y >>= 1;
    }
    return r;
}
bool MR(int n, int a) {
    if(n % a == 0) return 0;
    int cnt = -1;
    int d = n - 1;
    while(!(d & 1)) {
        d >>= 1;
        cnt++;
    }
    int p = lpow(a, d, n);
    if(p == 1 or p == n - 1) return 1;
    while(cnt--) {
        p = mul(p, p, n);
        if(p == n - 1) return 1;
    }
    return 0;
}
// deterministic in 1-2**78
bool isPrime_MR(int n) {
    for(auto p: {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if(n == p) return 1;
        if(n > 40 && !MR(n, p)) return 0;
    }
    if(n <= 40) return 0;
    return 1;
}

int32_t main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n;
    cin >> n;
    int ans = 0;
    while(n--) {
        int t;
        cin >> t;
        if(isPrime_MR(t * 2 + 1)) {
            ans++;
        }
    }
    cout << ans << '\n';
}

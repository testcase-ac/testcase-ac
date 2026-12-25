#include <algorithm>
#include <iostream>
#include <cmath>
#include <vector>
using namespace std;
#define int long long
#define rep(i, N) for(int i=0; i<N; i++)
#define all(x) x.begin(), x.end()

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int n;
    cin >> n;
    vector<int> a(n);
    rep(i, n) cin >> a[i];
    if(n == 0) {
        return !(cout << 0);
    }
    sort(all(a));
    int trun = round(n * 0.15);
    int sm = 0, cnt = 0;
    for(int i=trun; i<n-trun; i++) {
        sm += a[i];
        cnt++;
    }
    cout << ((int)round(1.0 * sm / cnt));
}

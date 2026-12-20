#include <bits/stdc++.h>
using namespace std;
#define int long long

int solve(int x) {
    int ret = 0;
    for(int i = 1; i < 60; i++) {
        int t = (1LL << i);
        int cnt = x / t, rm = x % t;
        ret += cnt * (t / 2) + max(0LL, rm - (t / 2) + 1);
    }
    return ret;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int A, B;
    cin >> A >> B;
    cout << solve(B) - solve(A - 1);
}

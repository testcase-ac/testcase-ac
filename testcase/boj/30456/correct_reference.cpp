#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, L;
    cin >> N >> L;
    if(N >= 1) {
        cout << N;
        for(int i=0; i<L-1; i++) {
            cout << 1;
        }
    } else {
        cout << 1;
        for(int i=0; i<L-1; i++) {
            cout << 0;
        }
    }

}

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
#define int long long
#define rep(i, N) for(int i=0; i<N; i++)
#define all(x) x.begin(), x.end()

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int T;
    cin >> T;
    while(T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        rep(i, N) cin >> A[i];
        sort(A.begin(), A.end());
        bool found = 0;
        int ans = 0;
        for(int i=0, j=0; i<A.size(); i=j) {
            while(j < N && A[i] == A[j]) j++;
            if(j - i > N/2) {
                found = 1;
                ans = A[i];
                break;
            }
        }
        if(found) {
            cout << ans << '\n';
        } else {
          cout << "SYJKGW\n";
        }

    }
}
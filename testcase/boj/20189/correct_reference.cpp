#include <bits/stdc++.h>
#define int long long
using namespace std;
int N, K, Q;
int calc_dist(int pos, int togo) {
    if(togo < pos)
        togo += N;
    return togo - pos;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> N >> K >> Q;
    vector<vector<int>> arr(N + 1, vector<int>(K));
    for(int i = 1; i <= N; i++) {
        for(int j = 0; j < K; j++) {
            cin >> arr[i][j];
        }
    }

    int dist = 0, first_dist = 0;
    for(int i = 1; i <= N; i++) {
        for(int j = 0; j < K; j++) {
            dist += calc_dist(i, arr[i][j]);
            if(i == 1)
                first_dist += calc_dist(i, arr[i][j]);
        }
    }
    if(dist && !first_dist)
        dist += N;
    int time = dist / N;
    cout << ((time <= Q) ? 1 : 0);
}

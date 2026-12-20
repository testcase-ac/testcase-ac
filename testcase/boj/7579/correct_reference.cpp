#include <iostream>
#include <vector>
#include <climits>
using namespace std;
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N, M;
    cin >> N >> M;
    vector<int> mem(N+1), cost(N+1);
    for(int i=1; i<=N; i++) cin >> mem[i];
    for(int i=1; i<=N; i++) cin >> cost[i];

    // dp[i][c]: using until ith item, and at cost c, what is the maximum memory I can get?
    vector<vector<int>> dp(N+1, vector<int>(10001, INT_MIN));
    dp[0][0] = 0;
    for(int i=1; i<=N; i++) {
        for(int c=0; c<=10000; c++) {
            dp[i][c] = dp[i-1][c];
            if(c - cost[i] >= 0) {
                dp[i][c] = max(dp[i][c], dp[i-1][c-cost[i]] + mem[i]);
            }
        }
    }
    for(int c=0; c<=10000; c++) {
        if(dp[N][c] >= M) {
            return !(cout << c);
        }
    }
}

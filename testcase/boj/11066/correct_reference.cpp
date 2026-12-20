#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int T;
	cin >> T;
	while(T--) {
		int n;
		cin >> n;
		vector<int> arr(n);
		rep(i, n)
			cin >> arr[i];
		int dp[n][n]; set0(dp);
		int accsum[n][n];
		rep(i, n) {
			accsum[i][i] = arr[i];
			for(int j=i+1; j<n; j++) {
				accsum[i][j] = accsum[i][j-1] + arr[j];
			}
		}
		for(int dist=1; dist<=n-1;dist++) {
			for(int i=0; i<n-dist; i++) {
				int j = i+dist;
				dp[i][j] = INT_MAX;
				for(int k=i; k<j; k++)
					dp[i][j] = min(dp[i][j], dp[i][k] + dp[k+1][j] + accsum[i][j]);
				//if(i==0 && j==3) printf("dp[0][1]=%d, dp[2][3]=%d\n", dp[0][1], dp[2][3]);
				//printf("accsum[%d][%d]=%d, dp[%d][%d]=%d\n", i, j, accsum[i][j], i, j, dp[i][j]);
			}
		}
		cout << dp[0][n-1] << '\n';
	}
}

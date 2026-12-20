#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<int> arr(n), dp(n);
	rep(i, n) cin >> arr[i];
	rep(i, n) dp[i] = -1;
	dp[n-1] = 0;
	for(int i=n-2; i>=0; i--) {
		for(int j=1; j<=arr[i] && i+j<n; j++) {
			if(dp[i+j] != -1) {
				dp[i] = (dp[i]==-1? dp[i+j]+1 :min(dp[i], dp[i+j]+1));
			}
		}
		//printf("dp[%d] set as %d\n", i, dp[i]);
	}
	cout << dp[0];
}

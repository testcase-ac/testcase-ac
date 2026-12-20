#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	int arr[n]; set0(arr);
	int dp[n][2]; set0(dp);
	//dp[i][0]: length of longest increasing subseq end at index i
	//dp[i][1]: length of longest bitonic subseq end at index i, which decreases at least for last two number
	rep(i, n) cin >> arr[i];
	dp[0][0] = 1;
	dp[0][1] = 1;
	for(int i=1; i<n; i++) {
		dp[i][0] = 1;
		dp[i][1] = 1;
		for(int j=0; j<i; j++) {
			if(arr[j] < arr[i])
				dp[i][0] = max(dp[i][0], dp[j][0] + 1);
			if(arr[j] > arr[i])
				dp[i][1] = max(max(dp[i][1], dp[j][0] + 1), dp[j][1] + 1);
		}
	}
	int ans = 0;
	/*
	rep(i, n) cout << dp[i][0] << ' ';
	cout << '\n';
	rep(i, n) cout << dp[i][1] << ' ';
	cout << '\n';
	*/
	rep(i, n) {
		ans = max(max(ans, dp[i][0]),dp[i][1]);
	}
	cout << ans;
}

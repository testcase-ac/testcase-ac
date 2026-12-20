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
	ios::sync_with_stdio(false);cin.tie(NULL);
	string s1, s2;
	cin >> s1 >> s2;
	int dp[sz(s1)+1][sz(s2)+1], path[sz(s1)+1][sz(s2)+1]; // dp[i][j]: lcs of s1[:i] and s2[:j]
	set0(dp), set0(path);
	for(int i=1; i<=sz(s1); i++) {
		for(int j=1; j<=sz(s2); j++) {
			if(s1[i-1] == s2[j-1]) {
				dp[i][j] = dp[i-1][j-1] + 1;
				path[i][j] = 3; // goto path[i-1][j-1] and take character
			} else {
				if(dp[i-1][j] >= dp[i][j-1]) {
					dp[i][j] = dp[i-1][j];
					path[i][j] = 1; // goto path[i-1][j]
				} else {
					dp[i][j] = dp[i][j-1];
					path[i][j] = 2; // goto path[i][j-1]
				}
			}
		}
	}
	int i = sz(s1), j = sz(s2);
	string ans;
	while(i && j) {
		if(path[i][j] == 3) {
			ans = (s1[i-1] + ans);
			i--;
			j--;
		} else if(path[i][j] == 1) {
			i--;
		} else if(path[i][j] == 2) {
			j--;
		}
	}
	cout << dp[sz(s1)][sz(s2)] << '\n' << ans;

}

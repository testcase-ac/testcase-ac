#include <bits/stdc++.h>
using namespace std;
const int MX = 1e6+1;
int dp[MX], nxt[MX];
void check(int i, int n) {
	if(dp[i] > dp[n]+1) {
		dp[i] = dp[n]+1;
		nxt[i] = n;
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	memset(dp, 0x3f, sizeof dp);
	dp[1] = 0;
	for(int i=2; i<MX; i++) {
		if(i % 2 == 0)
			check(i, i/2);
		if(i % 3 == 0)
			check(i, i/3);
		check(i, i-1);
	}
	int n;
	cin >> n;
	cout << dp[n] << '\n';
	while(n) {
		cout << n << ' ';
		n = nxt[n];
	}
}

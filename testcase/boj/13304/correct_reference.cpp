#include <bits/stdc++.h>
using namespace std;

int cnt[2][6];
int d(int a, int b) {
	return (a+b-1)/b;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, k;
	cin >> n >> k;
	while(n--) {
		int s, y;
		cin >> s >> y;
		cnt[s][y-1]++;
	}
	int ans = d(cnt[0][0]+cnt[1][0]+cnt[0][1]+cnt[1][1],k);
	ans += d(cnt[0][2]+cnt[0][3], k);
	ans += d(cnt[1][2]+cnt[1][3], k);
	ans += d(cnt[0][4]+cnt[0][5], k);
	ans += d(cnt[1][4]+cnt[1][5], k);
	cout << ans;
}

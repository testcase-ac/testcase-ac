#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f;
char arr[101];
int dp[100][100][101];
int f(int l, int r, int k) {
	int &ret = dp[l][r][k];
	if(ret != -1)
		return ret;
	if(k <= 0)
		return INF;
	if(l+1 == r) {
		return arr[l] == arr[r] ? INF : 3;
	}
	if((r-l)%2 == 0) {
		return INF;
	}
	ret = f(l, r, k-1);
	if(arr[l] != arr[r]) {
		ret = min(ret, f(l+1, r-1, k-1) + 2*k+(r-l));
	}
	for(int t=l+1; t<r; t+=2) {
		ret = min(ret, f(l, t, k) + f(t+1, r, k));
	}
	return ret;
}
vector<pair<int, int>> ansv;
void getans(int l, int r, int k) {
	int& ret = dp[l][r][k];
	if(l+1 == r) {
		ansv.push_back({l, r});
	} else if(f(l+1, r-1, k-1)+2*k+(r-l) == ret) {
		ansv.push_back({l, r});
		getans(l+1, r-1, k-1);
	} else if(f(l, r, k-1) == ret) {
		getans(l, r, k-1);
	} else {
		for(int t=l+1; t<r; t+= 2) {
			if(f(l, t, k) + f(t+1, r, k) == ret) {
				getans(l, t, k);
				getans(t+1, r, k);
				break;
			}
		}
	}
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	memset(dp, -1, sizeof dp);
	int n;
	cin >> n >> arr;
	for(int i=1;;i++) {
		if(f(0, n-1, i) < INF) {
			cout << f(0, n-1, i) << '\n';
			getans(0, n-1, i);
			sort(ansv.begin(), ansv.end());
			for(auto [a, b]: ansv) {
				cout << a+1 << ' ' << b+1 << '\n';
			}
			break;
		}
	}
}

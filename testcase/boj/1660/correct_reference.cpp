#include <bits/stdc++.h>
using namespace std;

int ans[300001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<int> possible = {1};
	int t = 1;
	for(int i=2;; i++) {
		t += i;
		if(possible.back()+t > n) break;
		possible.push_back(possible.back()+t);
	}
	for(int i=1; i<=n; i++) {
		ans[i] = INT_MAX;
		for(int p: possible) {
			if(p > i) break;
			ans[i] = min(ans[i], ans[i-p]+1);
		}
	}
	cout << ans[n];
}

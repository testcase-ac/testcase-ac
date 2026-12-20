#include <bits/stdc++.h>
using namespace std;
vector<int> buk[5001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n; i++) {
		int x, y;
		cin >> x >> y;
		buk[y].push_back(x);
	}
	int ans = 0;
	for(int i=1; i<=n; i++) {
		if(!buk[i].size()) continue;
		sort(buk[i].begin(), buk[i].end());
		for(int j=0; j<buk[i].size(); j++) {
			int d = 1e9;
			if(j) d = buk[i][j] - buk[i][j-1];
			if(j+1 < buk[i].size())
				d = min(d, buk[i][j+1]-buk[i][j]);
			ans += d;
		}
	}
	cout << ans;
}

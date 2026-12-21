#include <bits/stdc++.h>
using namespace std;
const int MX = 2019;
vector<pair<int, int>> qry[MX]; // r, b
int arrive[MX], na[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, c, m;
	cin >> n >> c >> m;
	for(int i=0; i<m; i++) {
		int l, r, b;
		cin >> l >> r >> b;
		qry[l].push_back({r,b});
	}
	int ans = 0;
	for(int i=1; i<=n; i++) {
		if(arrive[i])
			ans += arrive[i];
		memcpy(na, arrive, sizeof na);
		for(auto pr: qry[i])
			na[pr.first] += pr.second;
		int acc = 0;
		for(int j=i+1; j<=n; j++) {
			int load = min(c-acc, na[j]);
			acc += load;
			arrive[j] = load;
		}
	}
	cout << ans;
}

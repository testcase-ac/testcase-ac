#include <bits/stdc++.h>
using namespace std;
map<int, vector<int>> mp;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	while(n--) {
		int x, y;
		cin >> x >> y;
		mp[y].push_back(x);
	}
	long long ans = 0;
	for(auto& pr: mp) {
		auto& v = pr.second;
		sort(v.begin(), v.end());
		if(v.size() == 1) continue;
		for(int i=0; i<v.size(); i++) {
			int t = 1e9;
			if(i) t = v[i] - v[i-1];
			if(i+1 < v.size()) t = min(t, v[i+1]-v[i]);
			ans += t;
		}
	}
	cout << ans;
}

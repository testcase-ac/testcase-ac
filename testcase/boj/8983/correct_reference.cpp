#include <bits/stdc++.h>
using namespace std;
int shoot[100000];
pair<int, int> animal[100000];
int dist(pair<int, int> a, pair<int, int> b) {
	return abs(a.first-b.first) + abs(a.second-b.second);
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int m, n, l;
	cin >> m >> n >> l;
	for(int i=0; i<m; i++) {
		cin >> shoot[i];
	}
	for(int i=0; i<n; i++) {
		cin >> animal[i].first >> animal[i].second;
	}
	sort(shoot, shoot+m);
	int ans = 0;
	for(int i=0; i<n; i++) {
		auto pr = animal[i];
		int lb = lower_bound(shoot, shoot+m, pr.first) - shoot;
		bool ok = false;
		if(lb != m && dist(pr, {shoot[lb], 0}) <= l)
			ok = true;
		else if(lb && dist(pr, {shoot[lb-1], 0}) <= l)
			ok = true;
		ans += ok;
	}
	cout << ans;
}

#include <bits/stdc++.h>
using namespace std;
#define int long long
int cur[30], has[100000][30];
void st(int i, int v=1) {
	for(int j=0; j<30; j++) {
		cur[j] += has[i][j] * v;
	}
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, x, d;
	cin >> n >> x >> d;
	vector<pair<int, int>> stu;
	for(int i=0; i<n; i++) {
		int m, p;
		cin >> m >> p;
		stu.push_back({p, i});
		for(int j=0; j<m; j++) {
			int t;
			cin >> t;
			t--;
			has[i][t]++;
		}
	}
	sort(stu.begin(), stu.end());
	int ans = 0;
	for(int i=0, j=0; i<n;) {
		while(j < n && stu[i].first+d >= stu[j].first) {
			st(stu[j].second);
			j++;
		}
		int len = j-i, cnt = 0;
		for(int k=0; k<30; k++) {
			if(cur[k] != len && cur[k])
				cnt++;
		}
		//printf("at i=%d, j=%d; alls = %d, least = %d\n", i, j, alls, least);
		ans = max(ans, len*cnt);
		st(stu[i].second, -1);
		i++;
	}
	cout << ans;
}

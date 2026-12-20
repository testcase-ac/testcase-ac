#include <bits/stdc++.h>
using namespace std;

int arr[20][20], di[]={1,0,0,-1}, dj[]={0,1,-1,0}, x, y, n, sz = 2, cnt, ans;
vector<pair<int, int>> bucket[400];
bool seen[20][20];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n;
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			cin >> arr[i][j];
			if(arr[i][j] == 9) {
				x = i, y = j;
				arr[i][j] = 0;
			}
		}
	}
	while(1) {
		for(auto& v: bucket)
			v.clear();
		memset(seen, 0, sizeof seen);
		seen[x][y] = 1;
		queue<pair<int, int>> que({{x,y}});
		int d = 1;
		while(!que.empty()) {
			int s = que.size();
			while(s--) {
				int i, j;
				tie(i,j) = que.front();
				que.pop();
				for(int t=0; t<4; t++) {
					int ti = i+di[t], tj = j+dj[t];
					if(0 <= ti && ti < n && 0 <= tj && tj < n && arr[ti][tj] <= sz && !seen[ti][tj]) {
						if(arr[ti][tj] && arr[ti][tj] < sz) bucket[d].push_back({ti,tj});
						seen[ti][tj] = 1;
						que.push({ti, tj});
					}
				}
			}
			d++;
		}
		int t = 1;
		while(t < d && bucket[t].empty()) t++;
		if(t == d) {
			return !(cout << ans);
		}
		auto &v = bucket[t];
		sort(v.begin(), v.end());
		int i, j;
		tie(i, j) = v[0];
		if(arr[i][j] && arr[i][j] < sz) {
			x = i, y = j;
			ans += t;
			arr[i][j] = 0;
			cnt++;
			if(cnt == sz) {
				sz++;
				cnt = 0;
			}
		}
	}
}

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 3e5+2;
vector<int> adj[MX];
int d[MX], seen[MX], num[MX], cnt[MX], child[MX];
vector<int> stk;
void dfs(int i, int p) {
	stk.push_back(i);
	seen[i] = 1;
	for(int a: adj[i]) {
		if(a == p) continue;
		if(!seen[a]) {
			d[a] = d[i]+1;
			dfs(a, i);
			if(num[a]) {
				cnt[i]++;
			}
			child[i]++;
		} else {
			if(d[a] < d[i]) {
				num[i]++;
				num[stk[d[a]+1]]--;
			}
		}	
	}
	num[p] += num[i];
	stk.pop_back();
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	for(int i=0; i<m; i++) {
		int x, y;
		cin >> x >> y;
		adj[x].push_back(y);
		adj[y].push_back(x);
	}
	dfs(1, 0);
	int ans = 0;
	for(int i=1; i<=n; i++) {
		if(n-1-((i != 1) + child[i]-cnt[i]) == m-adj[i].size()) {
			ans += i;
		}
	}
	cout << ans;
}

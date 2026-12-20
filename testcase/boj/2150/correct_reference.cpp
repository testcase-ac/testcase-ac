#include <bits/stdc++.h>
using namespace std;
const int MX = 10000;
vector<vector<int>> adj(MX), adjt(MX);
stack<int> st;
bool seen[MX];
vector<vector<int>> cc;
void dfs1(int i) {
	seen[i] = true;
	for(int a: adj[i]) {
		if(!seen[a])
			dfs1(a);
	}
	st.push(i);
}
void dfs2(int i) {
	seen[i] = true;
	cc.back().push_back(i);
	for(int a: adjt[i]) {
		if(!seen[a])
			dfs2(a);
	}
}
void scc(int v) {
	for(int i=0; i<v; i++)
		if(!seen[i])
			dfs1(i);
	memset(seen, 0, sizeof seen);
	while(!st.empty()) {
		int i = st.top();
		st.pop();
		if(!seen[i]) {
			cc.emplace_back();
			dfs2(i);
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int v, e;
	cin >> v >> e;
	while(e--) {
		int a, b;
		cin >> a >> b;
		a--, b--;
		adj[a].push_back(b);
		adjt[b].push_back(a);
	}
	scc(v);
	cout << cc.size() << '\n';
	for(vector<int> &c: cc)
		sort(c.begin(), c.end());
	sort(cc.begin(), cc.end(), [](vector<int> &a, vector<int> &b){return a[0] < b[0];});
	for(vector<int> &c: cc) {
		for(int a: c)
			cout << a+1 << ' ';
		cout << "-1\n";
	}
}

#include <bits/stdc++.h>
using namespace std;
int par[10001];
int f(int i) {
	return par[i] == i ? i : par[i] = f(par[i]);
}
struct Edge {
	int u, v, w;
};
Edge arr[100001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	for(int i=1; i<=n; i++)
		par[i] = i;
	int ans = 0;
	for(int i=0; i<m; i++) {
		cin >> arr[i].u >> arr[i].v >> arr[i].w;
	}
	sort(arr, arr+m, [](Edge& a, Edge& b) {return a.w < b.w;});
	for(int i=0; i<m; i++) {
		int u = f(arr[i].u), v = f(arr[i].v);
		if(u != v) {
			par[u] = v;
			ans += arr[i].w;
		}
	}
	cout << ans;
}

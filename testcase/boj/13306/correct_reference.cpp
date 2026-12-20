#include <bits/stdc++.h>
using namespace std;
const int MX = 2e5+2;
int edge[MX], par[MX];
int f(int i) {return par[i] == i ? i : par[i] = f(par[i]);}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, q;
	cin >> n >> q;
	for(int i=0; i<n; i++) {
		par[i+1] = i+1;
	}
	for(int i=2; i<=n; i++) {
		int j;
		cin >> j;
		edge[i] = j;
	}
	vector<tuple<int,int,int>> qry;
	vector<int> ans;
	for(int i=0; i<(n-1)+q; i++) {
		int x;
		cin >> x;
		if(x == 0) {
			int b;
			cin >> b;
			qry.push_back({x, b, 0});
		} else {
			int c, d;
			cin >> c >> d;
			qry.push_back({x, c, d});
		}
	}
	reverse(qry.begin(), qry.end());
	for(auto pr: qry) {
		int x, a, b;
		tie(x, a, b) = pr;
		if(x == 0) {
			b = edge[a];
			par[f(a)] = f(b);
		} else {
			ans.push_back(f(a) == f(b));
		}
	}
	reverse(ans.begin(), ans.end());
	for(int a: ans)
		cout << (a ? "YES\n" : "NO\n");
}

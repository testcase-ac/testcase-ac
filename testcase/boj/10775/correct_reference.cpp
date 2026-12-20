#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> par;
    int n;
    DSU(int a) {
        n = a;
        par.resize(n);
        for(int i=0; i<n; i++) {
            par[i] = i;
        }
    }
    int find(int i) {
        return i == par[i] ? i : par[i] = find(par[i]);
    }
    void join(int i, int j) {
        i = find(i), j = find(j);
        if(i != j) {
            par[j] = i;
        }
    }
    bool sameset(int i, int j) {
        return find(i) == find(j);
    }
};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m, ans = 0;
	cin >> n >> m;
	DSU dsu(n+1);
	for(int i=0; i<m; i++) {
		int t, f;
		cin >> t;
		f = dsu.find(t);
		if(f) {
			ans++;
			dsu.join(f-1, f);
		} else
			return !(cout << ans);
	}
	cout << ans;
}

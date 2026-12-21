#include <bits/stdc++.h>
using namespace std;
const int MX = 2e5+1;
struct edge {
	int v;
	//int c, w;
};
vector<edge> adj[MX];
struct segtree { // assignment update, max query
	int n;
	vector<int> t;
	segtree(){}
	segtree(int _n) {
		n = _n;
		t.resize(2*n);
	}
	void build() {
		for(int i=n-1; i; i--)
			t[i] = max(t[2*i], t[2*i+1]);
	}
	void update(int i, int v) {
		i += n;
		t[i] = v;
		while(i /= 2)
			t[i] = max(t[2*i], t[2*i+1]); 
	}
	int query(int l, int r) {
		l += n, r += n;
		if(l > r) swap(l, r);
		int ret = INT_MIN;
		while(l < r) {
			if(l&1) ret = max(ret, t[l++]);
			if(r&1) ret = max(ret, t[--r]);
			l /= 2, r /= 2;
		}
		return ret;
	}
};
struct HLD {
	vector<int> parent, depth, head, pos, heavy;
	int curpos;
	int n;
	segtree seg;
	HLD(int _n) {
		n = _n;
		seg = segtree(n);
		parent.resize(n);
		depth.resize(n);
		head.resize(n);
		pos.resize(n);
		heavy.resize(n, -1);
	}
	void build() {
		curpos = 0;
		dfs(0);
		decompose(0, 0);
		seg.build();
	}
	int dfs(int v) {
		int size = 1, max_c_size = 0;
		for(auto e: adj[v]) {
			if(e.v == parent[v]) continue;
			parent[e.v] = v, depth[e.v] = depth[v]+1;
			int c_size = dfs(e.v);
			size += c_size;
			if(c_size > max_c_size)
				max_c_size = c_size, heavy[v] = e.v;
		}
		return size;
	}
	void decompose(int v, int h) {
	    head[v] = h, pos[v] = curpos++;
	    if(heavy[v] != -1)
	        decompose(heavy[v], h);
	    for(auto e: adj[v]) {
	    	if(e.v == parent[v]) continue;
	    	if(e.v != heavy[v])
	    		decompose(e.v, e.v);
	    	// seg.update(pos[e.v], e.w);
	    }
	}
	int query(int a, int b) {
		int total = 0;
		for(;head[a] != head[b]; b = parent[head[b]]) {
			if(depth[head[a]] > depth[head[b]])
				swap(a, b);
			total = max(total, seg.query(pos[head[b]], pos[b]+1));
		}
		total = max(total, seg.query(pos[a]+1, pos[b]+1));
		return total;
	}
	void update(int i, int v) {
		seg.update(pos[i], v);
	}
};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, q;
	cin >> n >> q;
	for(int i=1; i<n; i++) {
		int t;
		cin >> t;
		adj[t-1].push_back({i});
		adj[i].push_back({t-1});
	}
	HLD hld(n);
	hld.build();
	while(q--) {
		int b, c, d;
		cin >> b >> c >> d;
		b--, c--;
		int ans = hld.query(b, c);
		cout << (ans ? "NO\n" : "YES\n");
		if(d == 1) {
			hld.update(ans ? c : b, 1);
		}
	}
}

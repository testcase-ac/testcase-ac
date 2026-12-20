#include <bits/stdc++.h>
using namespace std;
#define ll long long
// Dinic max-flow implementation adapted from Stanford ACM ICPC notebook.
// Upstream: https://github.com/jaehyunp/stanfordacm/blob/master/code/Dinic.cc
// Copyright (c) 2018 Jaehyun Park
// Licensed under the MIT License; see https://github.com/jaehyunp/stanfordacm/blob/master/LICENSE
// and this repository's LICENSE file for the MIT permission notice.
struct Edge {
	int u, v;
	ll cap, flow;
	Edge() {}
	Edge(int u, int v, ll cap): u(u), v(v), cap(cap), flow(0) {}
};

struct Dinic {
	int N;
	vector<Edge> E;
	vector<vector<int>> g;
	vector<int> d, pt;
	
	Dinic(int N): N(N), E(0), g(N), d(N), pt(N) {}

	void AddEdge(int u, int v, ll cap) {
		if (u != v) {
			E.emplace_back(u, v, cap);
			g[u].emplace_back(E.size() - 1);
			E.emplace_back(v, u, 0);
			g[v].emplace_back(E.size() - 1);
		}
	}

	bool BFS(int S, int T) {
		queue<int> q({S});
		fill(d.begin(), d.end(), N + 1);
		d[S] = 0;
		while(!q.empty()) {
			int u = q.front(); q.pop();
			if (u == T) break;
			for (int k: g[u]) {
				Edge &e = E[k];
				if (e.flow < e.cap && d[e.v] > d[e.u] + 1) {
					d[e.v] = d[e.u] + 1;
					q.emplace(e.v);
				}
			}
		}
		return d[T] != N + 1;
	}

	ll DFS(int u, int T, ll flow = -1) {
		if (u == T || flow == 0) return flow;
		for (int &i = pt[u]; i < g[u].size(); ++i) {
			Edge &e = E[g[u][i]];
			Edge &oe = E[g[u][i]^1];
			if (d[e.v] == d[e.u] + 1) {
				ll amt = e.cap - e.flow;
				if (flow != -1 && amt > flow) amt = flow;
				if (ll pushed = DFS(e.v, T, amt)) {
					e.flow += pushed;
					oe.flow -= pushed;
					return pushed;
				}
			}
		}
		return 0;
	}

	ll MaxFlow(int S, int T) {
		ll total = 0;
		while (BFS(S, T)) {
			fill(pt.begin(), pt.end(), 0);
			while (ll flow = DFS(S, T))
				total += flow;
		}
		return total;
	}
};

bool sieve[2001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=2; i<=2000; i++) {
		if(!sieve[i]) {
			for(int j=i*2; j<=2000; j+=i) {
				sieve[j] = true;
			}
		}
	}
	int n;
	cin >> n;
	int a[n];
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	vector<int> ans;
	for(int r=1; r<n; r++) {
		if(!sieve[a[0]+a[r]]) {
			Dinic dinic(n+2);
			for(int i=1; i<n; i++) {
				if(a[i]&1)
					dinic.AddEdge(n,i,1);
				else
					dinic.AddEdge(i,n+1,1);
			}
			for(int i=1; i<n; i++) {
				for(int j=i+1; j<n; j++) {
					if(i == r || j == r || sieve[a[i]+a[j]]) continue;
					if(a[i]&1) {
						dinic.AddEdge(i,j,1);
						//printf("edge added at %d-%d\n", i, j);
					} else {
						dinic.AddEdge(j,i,1);
						//printf("edge added at %d-%d\n", j, i);
					}
				}
			}
			ll f = dinic.MaxFlow(n,n+1);
			//printf("at r=%d, flow=%lld\n", r, f);
			if(f == n/2-1) {
				ans.push_back(a[r]);
			}
		}
	}
	if(ans.empty()) cout << -1;
	else {
		sort(ans.begin(), ans.end());
		for(int t: ans) cout << t << ' ';
	}
}

#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <functional>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define def function
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<vector<pair<int,int>>> adj(n);
	rep(i, n) {
		int u, v, w;
		cin >> u >> v;
		u--;
		do {
			cin >> w;
			v--;
			adj[u].emplace_back(v, w);
			adj[v].emplace_back(u, w);
			cin >> v;
		} while(v != -1);
	}
	auto findfarthest = [&](int s) {
		int far, maxdist=0;
		queue<int> que;
		vector<bool> seen(n);
		vector<int> dist(n);
		que.push(s);
		seen[s] = true;
		while(!que.empty()) {
			int q = que.front();
			que.pop();
			for(auto& pr: adj[q]) {
				if(!seen[pr.first]) {
					seen[pr.first] = true;
					dist[pr.first] = dist[q] + pr.second;
					if(dist[pr.first] > maxdist) {
						maxdist = dist[pr.first];
						far = pr.first;
					}
					que.push(pr.first);
				}
			}
		}
		return pair<int,int>(far, maxdist);	
	};
	int f = findfarthest(0).first;
	cout << findfarthest(f).second;
}

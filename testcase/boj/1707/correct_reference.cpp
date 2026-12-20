#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int T;
	cin >> T;
	while(T--) {
		int V, E;
		cin >> V >> E;
		vector<vector<int>> adj(V);
		vector<int> color(V, -1);
		rep(i, E) {
			int u, v;
			cin >> u >> v;
			u--, v--;
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
		queue<int> que;
		rep(i, V) {
			if(color[i] == -1) {
				color[i] = 0;
				que.push(i);
				while(!que.empty()) {
					int q = que.front();
					que.pop();
					bool canuse[] = {true, true};
					if(color[q] != -1) canuse[(color[q]?0:1)] = false;
					for(int a: adj[q]) {
						if(color[a] != -1)
							canuse[color[a]] = false;
						else
							que.push(a);
					}
					if(!canuse[0] && !canuse[1]) {
						cout << "NO\n";
						goto nexttc;
					}
					if(canuse[0])
						color[q] = 0;
					else
						color[q] = 1;
				}
			}
		}
		cout << "YES\n";
		nexttc:;
	}
}

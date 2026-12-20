#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include <stack>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	vector<vector<int>> adj(n);
	vector<bool> visited(n);
	int a, b;
	rep(i, m) {
		cin >> a >> b;
		a--; b--;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	int ans = 0;
	rep(i, n) {
		if(!visited[i]) {
			ans++;
			stack<int> stk;
			stk.push(i);
			visited[i] = true;
			while(!stk.empty()) {
				int visiting = stk.top();
				stk.pop();
				for(int tovisit: adj[visiting]) {
					if(!visited[tovisit]) {
						stk.push(tovisit);
						visited[tovisit] = true; 
					}
				}
			}
		}
	}
	cout << ans;
}

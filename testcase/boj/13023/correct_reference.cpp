#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
using namespace std;
vector<int> adj[2001];
bool seen[2001];
bool dfs(int i, int d) {
	if(seen[i]) return false;
	seen[i] = 1;
	if(d == 5) {
        return true;
	}
	for(int a: adj[i]) {
        if(dfs(a, d+1)) {
            seen[i] = 0;
            return true;
        }
    }
	seen[i] = 0;
    return false;
}

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	while(m--) {
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	for(int i=0; i<n; i++) {
		if(dfs(i, 1)) {
			cout << 1;
			return 0;
		}
	}
	cout << 0;
}

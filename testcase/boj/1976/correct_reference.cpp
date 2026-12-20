#include <bits/stdc++.h>
using namespace std;

int parent[200];
int find(int i) {return i == parent[i] ? i : parent[i] = find(parent[i]);}
void join(int i, int j) {parent[find(i)] = find(j);}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	for(int i=0; i<n; i++) {
		parent[i] = i;
	}
	for(int i=0; i<n; i++) {
		for(int j=0; j<n; j++) {
			int t;
			cin >> t;
			if(t) join(i, j);
		}
	}
	int a;
	cin >> a;
	a--;
	for(int i=0; i<m-1; i++) {
		int b;
		cin >> b;
		b--;
		if(find(a) != find(b)) return !(cout << "NO");
	}
	cout << "YES";
}

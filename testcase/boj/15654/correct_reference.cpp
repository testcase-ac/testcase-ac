#include <bits/stdc++.h>
using namespace std;
int a[8], seen[8];
vector<int> tp;
int n, m;
void f(int d) {
	if(d == m) {
		for(int i: tp) cout << i << ' ';
		cout << '\n';
	}
	for(int i=0; i<n; i++) {
		if(!seen[i]) {
			seen[i] = 1;
			tp.push_back(a[i]);
			f(d+1);
			tp.pop_back();
			seen[i] = 0;
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	sort(a, a+n);
	f(0);
}

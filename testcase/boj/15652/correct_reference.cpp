#include <bits/stdc++.h>
using namespace std;
int n, m;
vector<int> v;
void rec() {
	if(v.size() == m) {
		for(int i: v) cout << i << ' ';
		cout << '\n';
		return;
	}
	int s = (v.size() ? v.back() : 1);
	for(int i=s; i<=n; i++) {
		v.push_back(i);
		rec();
		v.pop_back();
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	rec();
}

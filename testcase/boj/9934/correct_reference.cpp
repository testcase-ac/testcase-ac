#include <bits/stdc++.h>
using namespace std;
vector<int> ans[10];
int a[1<<10];
void f(int d, int l, int len) {
	if(len == 1) {
		ans[d].push_back(a[l]);
		return;
	}
	ans[d].push_back(a[l+len/2]);
	f(d+1, l, len/2);
	f(d+1, l+len/2+1, len/2);
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int k;
	cin >> k;
	for(int i=0; i<(1<<k)-1; i++) {
		cin >> a[i];
	}
	f(0, 0, (1<<k)-1);
	for(int i=0; i<k; i++) {
		for(int t: ans[i])
			cout << t << ' ';
		cout << '\n';
	}
}

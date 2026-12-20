#include <bits/stdc++.h>
using namespace std;
const int MX = 5e5+1;
struct Path {
	int l, r, i;
};
Path arr[MX*2];
bool fail[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	int t = m;
	for(int i=0; i<m; i++) {
		cin >> arr[i].l >> arr[i].r;
		arr[i].i = i+1;
		if(arr[i].l < arr[i].r)
			arr[t++] = {arr[i].l+n, arr[i].r+n, i+1};
		else {
			arr[i].r += n;
		}
	}
	sort(arr, arr+t, [](Path a, Path b){return a.l == b.l ? a.r > b.r : a.l < b.l;});
	int cur = 0;
	for(int i=0; i<t; i++) {
		if(cur >= arr[i].r)
			fail[arr[i].i] = 1;
		cur = max(cur, arr[i].r);
	}
	for(int i=1; i<=m; i++) {
		if(!fail[i]) cout << i << ' ';
	}
}

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	int a[n];
	for(int i=0; i<n; i++) {
		cin >> a[i];
	}
	int l = *max_element(a, a+n), r = 1e9+7;
	while(r-l>1) {
		int mid = (l+r-1)/2, cnt = 1, acc = 0;
		for(int i=0; i<n; i++) {
			if(acc + a[i] > mid) {
				acc = 0;
				cnt++;
			}
			acc += a[i];
		}
		if(cnt <= m) {
			r = mid+1;
		} else
			l = mid+1;
	}
	cout << l;
}

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	int a[n], b[n];
	for(int i=0; i<n; i++) {
		cin >> a[i];
		b[i] = i < m;
	}
	sort(a, a+n);
	do {
		for(int i=0; i<n; i++)
			if(b[i]) cout << a[i] << ' ';
		cout << '\n';
	} while(prev_permutation(b, b+n));
}

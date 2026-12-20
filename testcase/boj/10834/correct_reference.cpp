#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, dir = 0;
	long long sp = 1;
	cin >> n;
	for(int i=0; i<n; i++) {
		int a, b, p;
		cin >> a >> b >> p;
		if(p)
			dir = !dir;
		sp = sp*b/a;
	}
	cout << dir << ' ' << sp;
}

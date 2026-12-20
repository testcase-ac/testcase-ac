#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int p, l, v;
	for(int i=1;;i++) {
		cin >> l >> p >> v;
		if(!p) break;
		printf("Case %d: %d\n", i, l*(v/p) + min(v%p, l));
	}
}

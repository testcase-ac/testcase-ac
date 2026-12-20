#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int c, k, p = 1;
	cin >> c >> k;
	for(int i=0; i<k; i++) {
		p *= 10;
	}
	cout << (c + p/2)/p*p;
}

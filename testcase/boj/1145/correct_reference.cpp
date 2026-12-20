#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int a[5];
	for(int i=0; i<5; i++)
		cin >> a[i];
	int p[] = {0,0,1,1,1};
	int ans = INT_MAX;
	do {
		int lcm = 0;
		for(int i=0; i<5; i++) {
			if(p[i]) {
				if(lcm) {
					int gcd = __gcd(lcm, a[i]);
					lcm = lcm*a[i]/gcd;
				} else {
					lcm = a[i];
				}
			}
		}
		ans = min(ans, lcm);
	} while(next_permutation(p,p+5));
	cout << ans;
}

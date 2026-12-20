#include <bits/stdc++.h>
using namespace std;
const int MX = 1e5+1;
int sieve[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=2; i*i<=MX; i++) {
		if(!sieve[i]) {
			for(int j=i*2; j<MX; j+=i) {
				sieve[j] = i;
			}
		}
	}
	int a, b, ans = 0;
	cin >> a >> b;
	for(int i=a; i<=b; i++) {
		int t = i, cnt = 1;
		while(sieve[t]) {
			t /= sieve[t];
			cnt++;
		}
		ans += (cnt != 1 && !sieve[cnt]);
	}
	cout << ans;
}

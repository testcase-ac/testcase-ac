#include <bits/stdc++.h>
using namespace std;

const int MX = 10000000;
bool sieve[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int k;
	cin >> k;
	for(int i=2;; i++) {
		if(!sieve[i]) {
			k--;
			if(!k) return !(cout << i);
			for(int j=i*2; j<MX; j+=i)
				sieve[j] = 1;
		}
	}
}

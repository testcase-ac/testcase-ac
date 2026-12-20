#include <bits/stdc++.h>
using namespace std;
const int MX = 1000001;
bool sieve[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	vector<int> prime;
	for(int i=2; i<MX; i++) {
		if(!sieve[i]) {
			prime.push_back(i);
			for(int j=i*2; j<MX; j+=i) {
				sieve[j] = 1;
			}
		}
	}
	map<int, tuple<int,int,int>> mp;
	for(int i=0; i<20; i++) {
		for(int j=i; j<20; j++) {
			for(int k=j; k<20; k++) {
				mp[prime[i]+prime[j]+prime[k]] = {prime[i],prime[j],prime[k]};
			}
		}
	}
	int n;
	cin >> n;
	for(int i=n-6; i>=2; i--) {
		if(sieve[i]) continue;
		if(mp.count(n-i)) {
			int a, b, c;
			tie(a, b, c) = mp[n-i];
			return !printf("%d %d %d %d", a, b, c, i);
		}
	}
	cout << -1;
}

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int SQ = 41233;
const double MAGIC = 0.607927124;
bool sieve[SQ];
int n, cnt;
vector<int> primes;
void f(int t, int num, int fac) {
	if(t == primes.size() || num > n) {
		cnt += n / num * fac;
		return;
	}
	for(int i=t; i<primes.size(); i++) {
		f(i+1, num*primes[i], fac*-1);
	}
	f(primes.size(), num, fac);
}
bool is_squarefree(int t) {
	for(int p: primes)
		if(t % p == 0)
			return 0;
	return 1;
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=2; i<SQ; i++) {
		if(!sieve[i]) {
			primes.push_back(i*i);
			for(int j=i*i; j<SQ; j+=i) {
				sieve[j] = 1;
			}
		}
	}
	int m;
	cin >> m;
	n = m / MAGIC;
	f(0, 1, 1);
	//printf("guess is %d. at this guess, real count is %d\n", n, cnt);
	if(cnt >= m) {
		while(cnt >= m) {
			if(is_squarefree(n))
				cnt--;
			n--;
		}
		cout << n+1 << '\n';
	} else {
		while(cnt < m) {
			n++;
			if(is_squarefree(n))
				cnt++;
		}
		cout << n;
	}
}

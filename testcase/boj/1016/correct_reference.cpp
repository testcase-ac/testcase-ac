#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	vector<bool> isprime(1000001, true);
	ll lo, hi;
	cin >> lo >> hi;
	for(ll i=2;;i++) {
		ll f = i*i;
		if(f > hi) break;
		for(ll k=f*(lo/f);k<=hi;k+=f) {
			if(k < lo) continue;
			isprime[k-lo] = false;
		}
	}
	ll ans = 0;
	for(ll i=lo; i<=hi; i++) {
		if(isprime[i-lo])
			ans++;
	}
	cout << ans;
}

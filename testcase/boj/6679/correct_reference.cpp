#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int calc(int n, int base) {
	int ret = 0;
	while(n) {
		ret += n % base;
		n /= base;
	}
	return ret;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	for(int i=2992; i<=9999; i++) {
		int a = calc(i, 10), b = calc(i, 12), c = calc(i, 16);
		if(a == b && b == c) cout << i << '\n';
	}
}

#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
char even[104], odd[104];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	if(n == 1) return !(cout << '*');
	if(n&1) {
		rep(i,n) even[i] = (i%2==0?'*':' ');
		rep(i,n-1) odd[i] = (i%2==0?' ':'*');
	} else {
		rep(i,n-1) even[i] = (i%2==0?'*':' ');
		rep(i,n) odd[i] = (i%2==0?' ':'*');		
	}
	rep(i, 2*n) {
		if(i&1) cout << odd << '\n';
		else cout << even << '\n';
	}
}

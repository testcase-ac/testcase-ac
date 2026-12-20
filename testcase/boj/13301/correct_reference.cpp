#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

ll fibo[90];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	fibo[1] = fibo[2] = 1;
	for(int i=3; i<=n+1; i++) fibo[i] = fibo[i-2] + fibo[i-1];
	cout << (fibo[n]+fibo[n+1])*2;
}

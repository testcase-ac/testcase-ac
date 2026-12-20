#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<ll> v;
	while(n--) {
		ll t;
		cin >> t;
		if(t)
			v.push_back(t);
		else
			v.pop_back();
	}
	cout << accumulate(v.begin(), v.end(), 0);
}

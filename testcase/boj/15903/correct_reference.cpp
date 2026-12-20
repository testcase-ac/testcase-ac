#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;
struct comp {
	bool operator() (ll a, ll b) {
		return a > b;
	}
};
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	priority_queue<ll, vector<ll>, comp> pq;
	rep(i,n) {
		ll t;
		cin >> t;
		pq.push(t);
	}
	while(m--) {
		ll a, b;
		a = pq.top();
		pq.pop();
		b = pq.top();
		pq.pop();
		ll t = a+b;
		pq.push(t);
		pq.push(t);
	}
	ll ans = 0;
	while(!pq.empty()) {
		ans += pq.top();
		pq.pop();
	}
	cout << ans;
}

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
	queue<int> q;
	for(int i=1; i<=n; i++) q.push(i);
	bool thr = true;
	while(sz(q) > 1) {
		if(thr) {
			q.pop();
		}
		else {
			q.push(q.front());
			q.pop();
		}
		thr = !thr;
	}
	cout << q.front();
}

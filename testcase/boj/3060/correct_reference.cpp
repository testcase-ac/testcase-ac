#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<int> adj[7] = {{},{6,2,4},{1,3,5},{2,4,6},{3,5,1},{4,6,2},{5,1,3}};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		int n;
		cin >> n;
		ll a[7], b[7];
		for(int i=1; i<=6; i++)
			cin >> a[i];
		int t = 0;
		while(++t) {
			ll s = accumulate(a+1, a+7, 0ll);
			if(s > n) {
				cout << t << '\n';
				break;
			}
			memcpy(b, a, sizeof b);
			for(int i=1; i<=6; i++) {
				for(int k: adj[i])
					b[i] += a[k];
			}
			memcpy(a, b, sizeof a);
		}
	}
}

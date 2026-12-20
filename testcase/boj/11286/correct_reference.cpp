#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

struct comp {
	bool operator() (int i, int j) {
		return (abs(i) == abs(j) ? i > j : abs(i) > abs(j));
	}
};
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	priority_queue<int, vector<int>, comp> pq;
	while(n--) {
		int x;
		cin >> x;
		if(x) {
			pq.push(x);
		} else {
			cout << (pq.empty() ? 0 : pq.top()) << '\n';
			if(!pq.empty()) pq.pop();
		}
	}
}

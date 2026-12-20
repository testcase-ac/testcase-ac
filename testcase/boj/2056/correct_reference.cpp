#include <bits/stdc++.h>
using namespace std;

struct info {
	int ftime, ind;
	bool operator< (const info &i) const {
		return ftime > i.ftime;
	}
};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<vector<int>> next(n);
	vector<int> prevcnt(n), weight(n);
	priority_queue<info> pq;
	for(int i=0; i<n; i++) {
		cin >> weight[i];
		int c;
		cin >> c;
		prevcnt[i] = c;
		if(!c)
			pq.push({weight[i], i});
		while(c--) {
			int t;
			cin >> t;
			t--;
			next[t].push_back(i);
		}
	}
	int lasttime = 0;
	while(!pq.empty()) {
		auto p = pq.top();
		pq.pop();
		lasttime = p.ftime;
		for(int i: next[p.ind]) {
			prevcnt[i]--;
			if(!prevcnt[i]) {
				pq.push({lasttime+weight[i], i});
			}
		}
	}
	cout << lasttime;
}

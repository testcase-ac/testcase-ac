#include <bits/stdc++.h>
using namespace std;
pair<int, int> arr[100000];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	for(int i=0; i<n; i++) {
		int a, b, c, d;
		cin >> a >> b >> c >> d;
		arr[i] = {a*100+b, c*100+d};
        assert(arr[i].first < arr[i].second);
	}
	sort(arr, arr+n);
	priority_queue<int> pq; 
	int ans = 0, now = 301, i = 0;
	while(now <= 1130) {
		while(i < n && arr[i].first <= now)
			pq.push(arr[i++].second);
		if(pq.empty()) break;
		now = pq.top();
		pq.pop();
		ans++;
	}
	cout << (now <= 1130 ? 0 : ans);
}

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 2.5e5+2;
pair<int, int> arr[MX];
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	priority_queue<int> pq;
	for(int i=0; i<n; i++) {
		cin >> arr[i].first >> arr[i].second;
	}
	sort(arr, arr+n, [](auto a, auto b){return a.first+a.second < b.first+b.second;});
	int sum = 0;
	for(int i=0; i<n; i++) {
		auto [l, d] = arr[i];
		if(sum <= l) {
			sum += d;
			pq.push(d);
		} else if(sum - pq.top() <= l && d < pq.top()){
			sum -= pq.top();
			pq.pop();
			pq.push(d);
			sum += d;
		}
	}
	cout << pq.size();
}

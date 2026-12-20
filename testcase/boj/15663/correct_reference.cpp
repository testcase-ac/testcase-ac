#include <bits/stdc++.h>
using namespace std;
map<int, int> mp;
vector<pair<int, int>> arr;
vector<int> v;
int n, m;

void f(int p) {
	if(p == m) {
		for(int t: v)
			cout << t << ' ';
		cout << '\n';
	}
	for(int i=0; i<arr.size(); i++) {
		if(!arr[i].second) continue;
		v.push_back(arr[i].first);
		arr[i].second--;
		f(p+1);
		arr[i].second++;
		v.pop_back();
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	for(int i=0; i<n; i++) {
		int t;
		cin >> t;
		mp[t]++;
	}
	for(auto pr: mp)
		arr.push_back(pr);
	f(0);
}

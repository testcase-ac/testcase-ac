#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	deque<int> dq;
	int n;
	cin >> n;
	while(n--) {
		string s;
		cin >> s;
		if(s == "push") {
			int t;
			cin >> t;
			dq.push_back(t);
		} else if(s == "pop") {
			if(dq.size()) {
				cout << dq.front() << '\n';
				dq.pop_front();
			} else {
				cout << -1 << '\n';
			}
		} else if(s == "size") {
			cout << dq.size() << '\n';
		} else if(s == "empty") {
			cout << dq.empty() << '\n';
		} else if(s == "front") {
			cout << (dq.size() ? dq.front() : -1ll) << '\n';
		} else {
			cout << (dq.size() ? dq.back() : -1ll) << '\n';
		}
	}
}

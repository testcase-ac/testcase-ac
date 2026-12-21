#include <bits/stdc++.h>
using namespace std;
#define int long long
struct box {
	int a, b; // mx, mn
	int eval(int x) {
		return a*x - a*b;
	}
};

int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<box> arr(n);
	int ta = 0, tb = 0, ans = 0;
	for(int i=0; i<n; i++) {
		cin >> arr[i].a >> arr[i].b;
		if(arr[i].b > arr[i].a)
			swap(arr[i].a, arr[i].b);
		ta += arr[i].a;
		tb -= arr[i].a*arr[i].b;
	}
	sort(arr.begin(), arr.end(), [](auto a, auto b){return make_pair(a.a, -a.a*a.b) > make_pair(b.a,-b.a*b.b);});
	deque<box> dq;
	for(box c: arr) {
		if(dq.size()) {
			while(dq.size() >= 2 && dq.back().eval(c.a) >= dq[dq.size()-2].eval(c.a))
				dq.pop_back();
			int tans = ta*c.a+tb-dq.back().eval(c.a)-c.eval(c.a);
			ans = max(ans, tans);
		}
		while(dq.size() >= 2) {
			box a = dq[dq.size()-2], b = dq.back();
			if((b.a-c.a)*(-a.a*a.b+b.a*b.b) <= (b.a-a.a)*(-c.a*c.b+b.a*b.b)) {
				dq.pop_back();
			} else {
				break;
			}
		}
		dq.push_back(c);
	}
	cout << ans;
}

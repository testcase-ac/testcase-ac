#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int ans = 0;
	while(n--) {
		int cnt[7] = {};
		int four = 0, three = 0, mx = 0;
		vector<int> two;
		for(int i=0; i<4; i++) {
			int t;
			cin >> t;
			cnt[t]++;
			if(cnt[t] == 4) four = t;
			else if(cnt[t] == 3) three = t;
			else if(cnt[t] == 2) two.push_back(t);
			mx = max(mx, t);
		}
		if(four) ans = max(ans, 50000+four*5000);
		else if(three) ans = max(ans, 10000+three*1000);
		else if(two.size() == 2) ans = max(ans, 2000+(two[0]+two[1])*500);
		else if(two.size() == 1) ans = max(ans, 1000+two[0]*100);
		else ans = max(ans, mx*100);
	}
	cout << ans;
}

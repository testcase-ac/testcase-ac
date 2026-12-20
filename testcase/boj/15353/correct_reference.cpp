#include <bits/stdc++.h>
using namespace std;

char ac(char a, char b, bool& c) {
	int r = a-'0'+b-'0';
	if(c) r++;
	if(r >= 10) {
		r -= 10;
		c = 1;
	} else c = 0;
	return r+'0';
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string a, b, ans;
	cin >> a >> b;
	reverse(a.begin(), a.end());
	reverse(b.begin(), b.end());
	int n = a.size(), m = b.size();
	bool c = 0;
	for(int i=0; i<min(n,m); i++) {
		ans.push_back(ac(a[i], b[i], c));
	}
	for(int i=min(n,m); i<max(n,m); i++) {
		ans.push_back(ac(n<m?b[i]:a[i], '0', c));
	}
	if(c)
		ans.push_back('1');
	reverse(ans.begin(), ans.end());
	cout << ans;
}

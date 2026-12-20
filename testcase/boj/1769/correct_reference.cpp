#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string s;
	cin >> s;
	int ans = 0;
	while(s.size() > 1) {
		ans++;
		int t = 0;
		for(char c: s)
			t += c-'0';
		s = to_string(t);
	}
	cout << ans << '\n' << (stoi(s)%3 == 0 ? "YES" : "NO");
}

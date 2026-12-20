#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string s;
	cin >> s;
	int n = s.size(), cnt[2] = {};
	for(int i=0, j=0; i<n; i=j) {
		while(j < n && s[i] == s[j])
			j++;
		cnt[s[i]-'0']++;
	}
	cout << min(cnt[0], cnt[1]);
}

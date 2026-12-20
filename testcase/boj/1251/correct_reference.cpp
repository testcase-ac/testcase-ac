#include <bits/stdc++.h>
using namespace std;
char s[51], t[51], ans[51];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> s;
	int n = strlen(s);
	ans[0] = CHAR_MAX;
	for(int i=1; i<=n-2; i++) {
		for(int j=i+1; j<=n-1; j++) {
			memcpy(t, s, sizeof s);
			reverse(t, t+i);
			reverse(t+i, t+j);
			reverse(t+j, t+n);
			if(strcmp(t, ans) < 0)
				memcpy(ans, t, sizeof s);
		}
	}
	cout << ans;
}

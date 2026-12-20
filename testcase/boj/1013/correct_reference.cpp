#include <bits/stdc++.h>
using namespace std;
#define sz(s) ((int)s.size())

int main() {
	//ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		string s;
		cin >> s;
		bool ok[sz(s)+1] = {};
		ok[sz(s)] = true;
		for(int i=sz(s)-2; i>=0; i--) {
			if(s[i] == '0' && s[i+1] == '1' && ok[i+2])
				ok[i] = true;
			else {
				int j = i;
				if(s[j] == '1')
					j++;
				else continue;

				if(j < sz(s) && s[j] == '0')
					j++;
				else continue;

				bool cont = true;
				while(j < sz(s) && s[j] == '0') {
					cont = false;
					j++;
				}
				if(cont) continue;

				int cnt = 0;
				while(j < sz(s) && s[j] == '1') {
					j++;
					cnt++;
				}
				if(!cnt) continue;
				if(ok[j] || (cnt >= 2 && ok[j-1])) ok[i] = true;
			}
		}
		cout << (ok[0] ? "YES\n" : "NO\n");
	}
}

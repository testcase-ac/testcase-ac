#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string s;
	while(cin >> s) {
		if(s == "0") break;
		int n = s.size();
		for(int i=0; i<n/2; i++) {
			if(s[i] != s[n-1-i]) {
				cout << "no\n";
				goto nxt;
			}
		}
		cout << "yes\n";
		nxt:;
	}
}

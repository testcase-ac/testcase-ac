#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	string pt;
	cin >> pt;
	int at = 0;
	for(;;at++) {
		if(pt[at] == '*') break;
	}
	int l = at, r = (int)pt.size() - at - 1;
	pt = pt.substr(0, at) + pt.substr(at+1);
	while(n--) {
		string s;
		cin >> s;
		bool ok = true;
		if((int)pt.size() > (int)s.size()) {
			ok = false;
		} else {
			s = s.substr(0, l) + s.substr((int)s.size()-r);
			ok = (s == pt);
		}
		cout << (ok ? "DA\n" : "NE\n");
	}
}

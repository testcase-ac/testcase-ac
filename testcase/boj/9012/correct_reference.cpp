#include <iostream>
#include <stdio.h>
#include <stack>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	int t, cnt;
	string st;
	cin >> t;
	while(t--) {
		cnt = 0;
		cin >> st;
		bool yes = true;
		for(char c: st) {
			if(c == '(') {
				cnt++;
			} else {
				cnt--;
				if(cnt < 0) {
					yes = false;
					break;
				}
			}
		}
		if(yes && (cnt == 0))
			cout << "YES\n";
		else
			cout << "NO\n"; 
	}
}

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	string s;
	cin >> s;
	long long ans = 0, curr = 0;
	for(char c: s) {
		if(isdigit(c)) {
			curr *= 10;
			curr += (c-'0');
		} else {
			ans += curr;
			curr = 0;
		}
	}
	cout << (ans+curr);
}

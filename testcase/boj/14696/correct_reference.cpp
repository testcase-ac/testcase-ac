#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		int a[5] = {}, b[5] = {}, n, t;
		cin >> n;
		while(n--) {
			cin >> t;
			a[t]++;
		}
		cin >> n;
		while(n--) {
			cin >> t;
			b[t]++;
		}
		bool ok = 0;
		for(int i=4; i>=1; i--) {
			if(a[i] == b[i]) continue;
			ok = 1;
			if(a[i] > b[i])
				cout << "A\n";
			else
				cout << "B\n";
			break;
		}
		if(!ok) cout << "D\n";
	}
}

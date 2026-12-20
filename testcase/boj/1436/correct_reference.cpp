#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, k = 0;
	cin >> n;
	for(int i=666;; i++) {
		int t = i, cnt = 0;
		bool ok = 0;
		while(t) {
			if(t%10 == 6) {
				cnt++;
				if(cnt == 3) ok = 1;
			} else {
				cnt = 0;
			}
			t /= 10;
		}
		if(ok)
			k++;
		if(k == n)
			return !(cout << i);
	}
}

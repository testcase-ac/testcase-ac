#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int c = 0, d = 0;
	while(n--) {
		int a, b;
		cin >> a >> b;
		if(a>b) c++;
		else if(a<b) d++;
	}
	cout << c << ' ' << d;
}

#include <bits/stdc++.h>
using namespace std;
bool mark[2000*2001];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int lb, ub;
	set<pair<int, int>> st;
	cin >> lb >> ub;
	mark[1] = true;
	for(int i=lb; i<=ub; i++) {
		for(int j=1; j<i; j++) {
			int g = __gcd(i, j);
			mark[j/g*2000+i/g] = true;
		}
	}
	cout << accumulate(mark, mark+2000*2001, 0);
}

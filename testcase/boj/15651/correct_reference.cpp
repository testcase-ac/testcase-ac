#include <bits/stdc++.h>
using namespace std;
string v;
void rec(int n, int m) {
	if(m == 0) {
		cout << v << '\n';
		return;
	}
	for(char i='1'; i<='0'+n; i++) {
		v.push_back(i);
		v.push_back(' ');
		rec(n, m-1);
		v.pop_back();
		v.pop_back();
	}
}

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	rec(n,m);
}

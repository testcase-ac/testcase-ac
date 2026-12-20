#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int l, b, r, t, l2, b2, r2, t2;
	cin >> l >> b >> r >> t >> l2 >> b2 >> r2 >> t2;
	l = max(l, l2);
	r = min(r, r2);
	t = min(t, t2);
	b = max(b, b2);
	if(l > r || b > t)
		cout << "NULL";
	else if(l == r && b == t)
		cout << "POINT";
	else if(l == r || b == t)
		cout << "LINE";
	else
		cout << "FACE";

}

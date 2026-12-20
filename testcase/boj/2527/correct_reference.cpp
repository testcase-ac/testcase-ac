#include <bits/stdc++.h>
using namespace std;
int f(int l1, int r1, int l2, int r2) {
	if(l1 > l2) {
		swap(l1, l2);
		swap(r1, r2);
	}
	if(l2 > r1)
		return 0;
	if(r2 <= r1)
		return r2 - l2 + 1;
	return r1-l2+1;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=0; i<4; i++) {
		int x1, y1, x2, y2, x3, y3, x4, y4;
		cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
		int a = f(x1, x2, x3, x4), b = f(y1, y2, y3, y4);
		if(a >= 2 && b >= 2)
			cout << "a\n";
		else if((a >= 2 && b == 1)|| (a == 1 && b >= 2))
			cout << "b\n";
		else if(a == 1 && b == 1)
			cout << "c\n";
		else
			cout << "d\n";
	}
}

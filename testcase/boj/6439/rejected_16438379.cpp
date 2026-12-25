#include <bits/stdc++.h>
using namespace std;
bool in(int l, int r, int m) {
	return (l <= m && m <= r) || (r <= m && m <= l);
}
bool solve() {
	int xs, ys, xe, ye, xmn, ymn, xmx, ymx;
	cin >> xs >> ys >> xe >> ye >> xmn >> ymn >> xmx >> ymx;
	if(xmn > xmx)
		swap(xmn, xmx);
	if(ymn > ymx)
		swap(ymn, ymx);
	if(xs == xe)
		return in(xmn, xmx, xs) && (in(ymn, ymx, ys) || in(ymn, ymx, ye) || in(ys, ye, ymn));
	if(ys == ye)
		return in(ymn, ymx, ys) && (in(xmn, xmx, xs) || in(xmn, xmx, xe) || in(xs, xe, xmn));
	auto chk = [&](int x) {
		double y = ys + (ye-ys)*(1.*(x-xs)/(xe-xs));
		return in(xs, xe, x) && in(xmn, xmx, x) && in(ymn, ymx, y);
	};
	return chk(xs) || chk(xmn) || chk(xe) || chk(xmx);
}
int main() {
	int t;
	cin >> t;
	while(t--)
		cout << (solve() ? "T\n" : "F\n");
}
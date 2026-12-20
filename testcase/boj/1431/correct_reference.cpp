#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	string a[n];
	for(int i=0; i<n; i++)
		cin >> a[i];
	sort(a, a+n, [](string &x, string &y) {
		if(x.size() != y.size())
			return x.size() < y.size();
		int cx = 0, cy = 0;
		for(char c: x)
			if(isdigit(c))
				cx += c - '0';
		for(char c: y)
			if(isdigit(c))
				cy += c - '0';
		if(cx != cy)
			return cx < cy;
		return x < y;
	});
	for(string &s: a)
		cout << s << '\n';
}

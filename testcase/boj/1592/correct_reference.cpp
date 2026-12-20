#include <bits/stdc++.h>
using namespace std;

int main() {
	int n, m, l;
	cin >> n >> m >> l;
	int cnt[n] = {}, i = 0;
	while(++cnt[i] < m) {
		if(cnt[i]&1) i = (i+l)% n;
		else i = (i+n-l)%n;
	}
	cout << accumulate(cnt, cnt+n, 0)-1;
}

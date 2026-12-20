#include <bits/stdc++.h>
using namespace std;

int f(int n, int len, int m) {
	if(len == 0 || n % m == 0)
		return 0;
	if(n > m)
		return f(n%m, len, m);
	return f(n, len-n, m-n)+n;
}
int main() {
	int n, m;
	cin >> n >> m;
	cout << f(n, m, m);
}

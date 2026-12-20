#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
inline int abs(int a) {
	return (a < 0 ? -a : a);
}
int main() {
	int n;
	cin >> n;
	rep(line, 2*n-1) {
		rep(i, (n-1)-abs(line-(n-1))) cout << ' ';
		rep(i, abs(2*(n-line)-2)+1) cout << '*';
		cout <<'\n';
	}
}

#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>
#include <math.h>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
using namespace std;

int main() {
	int T, a, b, dist;
	cin >> T;
	while(T--) {
		cin >> a >> b;
		dist = b - a;
		int lowbnd = (int)(sqrt(dist));
		if(lowbnd * lowbnd == dist) {
			cout << (2 * lowbnd - 1) << '\n';
		} else if(dist <= lowbnd * (lowbnd + 1)) {
			cout << (2 * lowbnd) << '\n';
		} else {
			cout << (2 * lowbnd + 1) << '\n';
		}
	}
}

#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, f;
	cin >> n >> f;
	n = (n / 100) * 100;
	rep(i, 100) {
		if((n + i) % f == 0) {
			if(i < 10) {
				return !(cout << 0 << i);
			} else {
				return !(cout << i);
			}
		}
	}
}

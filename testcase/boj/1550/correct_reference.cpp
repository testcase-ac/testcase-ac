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
	string str;
	cin >> str;
	int ans = 0;
	for(char c: str) {
		ans *= 16;
		if(isdigit(c)) {
			ans += (c - '0');
		} else {
			ans += (c - 'A' + 10);
		}
	}
	cout << ans;
}

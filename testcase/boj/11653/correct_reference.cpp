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
	int n;
	cin >> n;
	while(n % 2 == 0) {
		cout << "2\n";
		n /= 2;
	}
	for(int i=3;;i+=2) {
		while(n % i == 0) {
			cout << i << '\n';
			n /= i;
		}
		if(n == 1) return 0;
	}

}

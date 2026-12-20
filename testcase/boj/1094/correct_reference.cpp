#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	unsigned int a;
	cin >> a;
	int ans = 0;
	while(a) {
		if(a % 2)
			ans++;
		a >>= 1;
	}
	cout << ans;
}

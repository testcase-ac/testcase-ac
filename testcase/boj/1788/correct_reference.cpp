#include <bits/stdc++.h>
using namespace std;
#define mod 1000000000
int fib[1000000];
int main() {
	fib[0] = 0;
	fib[1] = 1;
	int n;
	cin >> n;
	for(int i=2; i<=abs(n); i++) {
		fib[i] = (fib[i-1] + fib[i-2]) % mod;
	}
	if(n > 0) {
		printf("1\n%d", fib[n]);
	} else if(n == 0) {
		printf("0\n0");
	} else {
		n = -n;
		printf("%d\n%d", (n%2?1:-1), fib[n]);
	}
}

#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	vector<ll> fib(91);
	fib[1] = 1;
	for(int i=2; i<=90; i++)
		fib[i] = fib[i-1] + fib[i-2];
	int n;
	cin >> n;
	cout << fib[n];
}

#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

ll gcd(ll a, ll b) {
	return (b == 0 ? a : gcd(b, a % b));
}

int main() {
	ll a, b;
	cin >> a >> b;
	ll g = gcd(a, b);
	cout << g << '\n' << (a * b / g) << '\n';

}

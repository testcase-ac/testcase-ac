#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	int h, m, t;
	cin >> h >> m >> t;
	m += t;
	h += (m / 60);
	m %= 60;
	h %= 24;
	cout << h << ' ' << m;
}

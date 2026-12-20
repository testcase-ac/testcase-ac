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

int gcf(int a, int b) {
	if(a == 0) return b;
	else return gcf(b%a, a);
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int p1, q1, p2, q2;
	cin >> p1 >> q1 >> p2 >> q2;
	int p = p1*q2+p2*q1, q = q1*q2;
	int f = gcf(p, q);
	cout << (p / f) << ' ' << (q / f);
}

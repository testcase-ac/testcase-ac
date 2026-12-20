#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	int one, two, mult, temp;
	cin >> one >> two;
	mult = one * two;
	rep(i, 3) {
		temp = two % 10;
		two /= 10;
		cout << (temp * one) << '\n';
	}
	cout << mult << '\n';
}

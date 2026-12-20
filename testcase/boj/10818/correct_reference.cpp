#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, tmp, mx=INT_MIN, mn=INT_MAX;
	cin >> n;
	rep(i, n) {
		cin >> tmp;
		if(tmp > mx) mx=tmp;
		if(tmp < mn) mn=tmp;
	}
	cout << mn << ' ' << mx;
}

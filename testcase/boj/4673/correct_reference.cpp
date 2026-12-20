#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int i=0; i<(n); i++)
#define sz(x) ((int)((x).size()))

using namespace std;

int d(int n) {
	int res = n;
	while(n) {
		res += n % 10;
		n /= 10;
	}
	return res;
}

int main() {
	vector<bool> isSelfNum(10001, true);
	for(int i=1; i<=10000; i++) {
		int dn = d(i);
		if(dn <= 10000)
			isSelfNum[dn] = false;
	}
	for(int i=1; i<=10000; i++) {
		if(isSelfNum[i])
			cout << i << '\n';
	}
}

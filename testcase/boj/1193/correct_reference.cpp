#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	int n;
	cin >> n;
	int i, cumsum=0;
	for(i=1;;i++) {
		cumsum += i;
		if(cumsum >= n)
			break;
	}
	int diff = cumsum - n;
	if(i % 2 == 0) {
		cout << (i-diff) << '/' << (1+diff);
	} else {
		cout << (1+diff) << '/' << (i-diff);
	}

}

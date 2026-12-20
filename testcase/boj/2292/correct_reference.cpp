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
	if(n == 1) {
		cout << 1;
		return 0;
	}
	int factor = 0;
	for(int i=1;;i++) {
		factor += i;
		if(n <= 1+6*factor) {
			cout << (i+1);
			return 0;
		}
	}
}

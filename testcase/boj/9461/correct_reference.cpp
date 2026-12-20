#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	vector<ll> P(101);
	P[1]=P[2]=P[3] = 1;
	P[4]=P[5]=2;
	for(int i=6; i<=100; i++)
		P[i] = P[i-1] + P[i-5];
	int n, t;
	cin >> t;
	while(t--) {
		cin >> n;
		cout << P[n] << '\n';
	}

}

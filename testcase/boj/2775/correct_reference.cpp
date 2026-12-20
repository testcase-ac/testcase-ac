#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	vector<vector<ll>> arr(15, vector<ll>(15));
	rep(i, 15) arr[0][i] = i;
	for(int h=1; h<15; h++) {
		for(int r=1; r<15; r++) {
			arr[h][r] = arr[h][r-1] + arr[h-1][r];
		}
	}
	int k, n, t;
	cin >> t;
	while(t--) {
		cin >> k >> n;
		cout << arr[k][n] << '\n';
	}
	


}

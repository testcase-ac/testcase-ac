#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
using namespace std;

#define MAXN 1000
#define MOD 10007
ll nCr[MAXN+1][MAXN+1];


int main() {
	int n, m;
	cin >> n >> m;
	for(int i=1;i<=MAXN;i++) {
		nCr[i][0] = nCr[i][i] = 1;
		for(int j=1;j<i;j++) {
			nCr[i][j] = (nCr[i-1][j-1] +nCr[i-1][j]) % MOD;
		}
	}
	cout << nCr[n][m];
}

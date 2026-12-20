#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	ll n;
	cin >> n;
	int period = MOD / 10 * 15;
	vector<int> fibo(period);
	fibo[1] = 1;
	for(int i=2; i<period; i++)
		fibo[i] = (fibo[i-1] + fibo[i-2])%MOD;
	cout << fibo[n%period];
}

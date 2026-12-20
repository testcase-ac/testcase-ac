#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

#define MAXN 2500
bool ispali[MAXN][MAXN];
int lp[MAXN]; // least pali

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	string str;
	cin >> str;
	int n = sz(str);
	rep(i, n) {
		ispali[i][i] = true;
		int l = i-1, r = i+1;
		while(l >= 0 && r < n) {
			if(str[l] != str[r])
				break;
			ispali[l--][r++] = true;
		}
		l = i, r = i+1;
		while(l >= 0 && r < n) {
			if(str[l] != str[r])
				break;
			ispali[l--][r++] = true;
		}
	}
	rep(i, n) {
		if(ispali[0][i]) {
			lp[i] = 1;
		} else {
			lp[i] = MOD;
			for(int j=0; j<i; j++) {
				if(ispali[j+1][i])
					lp[i] = min(lp[i], lp[j]+1);
			}
		}
	}
	cout << lp[n-1];
}

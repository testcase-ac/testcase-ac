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

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<int> arr(n);
	rep(i, n) {
		cin >> arr[i];
	}
	bool ispali[n][n]; set0(ispali);
	rep(i, n) {
		ispali[i][i] = true;
		int l = i-1, r = i+1;
		while(l >= 0 && r < n) {
			if(arr[l] == arr[r]) {
				ispali[l][r] = true;
				l--, r++;
			} else break;
		}
	}
	rep(i, n-1) {
		int l = i, r = i+1;
		while(l >= 0 && r < n) {
			if(arr[l] == arr[r]) {
				ispali[l][r] = true;
				l--, r++;
			} else break;
		}
	}
	int m;
	cin >> m;
	rep(i, m) {
		int s, e;
		cin >> s >> e;
		cout << ispali[s-1][e-1] << '\n';
	}
}

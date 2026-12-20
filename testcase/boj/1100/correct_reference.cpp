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

int main() {
	vector<string> arr(8);
	rep(i, 8) cin >> arr[i];
	int ans = 0;
	rep(i, 4) {
		rep(j, 4) {
			if(arr[2*i][2*j] == 'F') ans++;
			if(arr[2*i+1][2*j+1] == 'F') ans++;
		}
	}
	cout << ans;
}

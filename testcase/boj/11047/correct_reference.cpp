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
#define NMAX 10
int arr[NMAX];

int main() {
	int n, k;
	cin >> n >> k;
	rep(i, n) cin >> arr[i];
	int ans = 0;
	for(int i=n-1;i>=0;i--) {
		ans += (k / arr[i]);
		k %= arr[i];
	}
	cout << ans;
}

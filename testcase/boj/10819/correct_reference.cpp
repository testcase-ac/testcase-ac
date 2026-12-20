#include <iostream>
#include <stdio.h>
#include <algorithm>
#include <vector>

#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	int n;
	cin >> n;
	vector<int> arr(n);
	rep(i, n) cin >> arr[i];
	sort(arr.begin(), arr.end());
	int ans = 0;
	do {
		int diff = 0;
		for(int i=0; i<n-1; i++) {
			diff += abs(arr[i+1] - arr[i]);
		}
		ans = max(ans, diff);
	} while(next_permutation(arr.begin(), arr.end()));
	cout << ans;
}

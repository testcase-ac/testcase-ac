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
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n, b;
	cin >> n >> b;
	vector<int> ans;
	while(n) {
		ans.push_back(n%b);
		n /= b;
	}
	reverse(ans.begin(), ans.end());
	for(int i: ans) {
		cout << (char)(i < 10? i+'0': i-10+'A');
	}
}

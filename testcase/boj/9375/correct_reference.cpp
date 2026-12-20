#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include <map>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int T;
	cin >> T;
	while(T--) {
		int n;
		string str1, str2;
		cin >> n;
		map<string, int> clmap;
		rep(i, n) {
			cin >> str1 >> str2;
			clmap[str2]++;
		}
		ll ans = 1;
		for(auto kv: clmap) {
			ans *= (kv.second+1);
		}
		ans--;
		cout << ans << '\n';
	}
}

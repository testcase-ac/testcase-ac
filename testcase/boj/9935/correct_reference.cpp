#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <deque>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	string str, exp;
	cin >> str >> exp;
	deque<char> ans;
	for(char c: str) {
		ans.push_back(c);
		while(sz(ans) >= sz(exp)) {
			for(int i=0;i<sz(exp);i++) {
				if(exp[i] != ans[sz(ans)-sz(exp)+i])
					goto out;
			}
			rep(i, sz(exp)) ans.pop_back();
		}
		out:;
	}
	if(!sz(ans)) return !(cout << "FRULA");
	rep(i, sz(ans)) cout << ans[i];
}

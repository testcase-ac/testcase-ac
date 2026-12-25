#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <functional>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define def function
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	string s, temp;
	cin >> s;
	int ans = 0;
	bool hasneg = false;
	for(char c: s) {
		if(c == '+' || c == '-') {
			int i = stoi(temp);
			if(i > 0 && hasneg)
				ans -= i;
			else
				ans += i;
			if(i < 0)
				hasneg = true;
			temp = c;
		} else {
			temp += c;
		}
	}
	int i = stoi(temp);
	ans += (i > 0 && hasneg ? -i:i);
	cout << ans;
}

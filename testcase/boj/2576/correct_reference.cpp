#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int oddcnt=0, oddsum=0, oddmin=200, inp;
	rep(i, 7) {
		cin >> inp;
		if(inp % 2) {
			oddcnt++;
			oddsum+=inp;
			oddmin = min(oddmin, inp);
		}
	}
	if(!oddcnt) cout << -1;
	else cout << oddsum << '\n' << oddmin;
}

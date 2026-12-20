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
	int a,b;
	cin >> a >> b;
	while(1) {
		if(a==0) return 0;
		if(b % a == 0) cout << "factor\n";
		else if(a % b == 0) cout << "multiple\n";
		else cout << "neither\n";
		cin >> a >> b;
	}
}

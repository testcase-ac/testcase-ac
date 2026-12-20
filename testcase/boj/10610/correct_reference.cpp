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

bool rev(char a, char b) {
	return a>b;
}
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	string str;
	cin >> str;
	bool has0 = false;
	int sumdigit = 0;
	for(char c: str) {
		if(c == '0')
			has0 = true;
		else
			sumdigit += (c - '0');
	}
	if(has0 && sumdigit % 3 == 0) {
		sort(str.begin(), str.end(), rev);
		cout << str;
	}
	else cout << -1;

}

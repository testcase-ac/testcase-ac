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
/*
winning[1] = first
winning[2] = second
winning[3] = first, trivial.
winning[4] = second, since winning[4-1] and winning [4-3] are both first. First one taking any choice reduces this game to game with 1 or 3 stones where first now plays second.
winning[5] = first, since...
*/
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	if(n % 2 == 0)
		cout << "CY";
	else
		cout << "SK";
}

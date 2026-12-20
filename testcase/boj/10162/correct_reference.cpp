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
	int t;
	cin >> t;
	int a=0, b=0, c=0;
	while(t >= 300) {
		t -= 300;
		a++;
	}
	while(t >= 60) {
		t -= 60;
		b++;
	}
	while(t >= 10) {
		t -= 10;
		c++;
	}
	if(!t)
		printf("%d %d %d", a, b, c);
	else
		cout << -1;
}

#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int solve(int i) {
	int num = i;
	while(i) {
		num += (i%10);
		i /= 10;
	}
	return num;
}

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	string str;
	cin >> str;
	int offset = sz(str) * 10;
	int num = stoi(str);
	for(int i=num-offset; i<num; i++) {
		while(i < 1) i++;
		if(solve(i) == num) {
			return !(cout << i);
		}
	}
	cout << 0;
}

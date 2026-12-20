#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 45678
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int N;
	cin >> N;
	int num = 5;
	int addi = 7;
	int n = 1;
	while(n < N) {
		num += addi;
		addi = addi+3;
		num %= MOD;
		addi %= MOD;
		n++;
	}
	cout << num;
}

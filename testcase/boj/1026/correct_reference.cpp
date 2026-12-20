#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>
#include <algorithm>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

bool func(int a, int b) {
	return (a > b);
}

int main() {
	int n;
	cin >> n;
	vector<int> A(n), B(n);
	rep(i, n) cin >> A[i];
	rep(i, n) cin >> B[i];
	sort(A.begin(), A.end());
	sort(B.begin(), B.end(), func);
	int sum = 0;
	rep(i, n) {
		sum += A[i] * B[i];
	}
	cout << sum;
}

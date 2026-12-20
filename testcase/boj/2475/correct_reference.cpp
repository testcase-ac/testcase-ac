#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	int arr[5];
	rep(i, 5) cin >> arr[i];
	int sum = 0;
	rep(i, 5) sum += arr[i] * arr[i];
	cout << (sum % 10);
}

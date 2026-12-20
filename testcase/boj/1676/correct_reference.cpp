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
	int n, num, cnt2 = 0, cnt5 = 0;
	cin >> n;
	for(int i=2; i<=n; i++){
		num = i;
		while(num % 2 == 0) {
			num /= 2;
			cnt2++;
		}
		while(num % 5 == 0) {
			num /= 5;
			cnt5++;
		}
	}
	cout << (cnt2 < cnt5 ? cnt2 : cnt5);
}

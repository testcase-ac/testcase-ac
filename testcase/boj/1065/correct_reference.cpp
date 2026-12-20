#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int i=0; i<(n); i++)
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
	int n, cnt=0, num;
	cin >> n;
	for(int i=1; i<=n; i++) {
		if(i < 100) {
			cnt++;
			continue;
		}
		num = i;
		int digitBack = num % 10;
		num/=10;
		int digitFront = num % 10;
		num/=10;
		int diff = digitFront - digitBack;
		bool ishan = true;
		while(num) {
			digitBack = digitFront;
			digitFront = (num%10);
			if(digitFront - digitBack != diff) {
				ishan = false;
				break;
			}
			num /= 10;
		}
		if(ishan)
			cnt++;
	}
	cout << cnt;
}

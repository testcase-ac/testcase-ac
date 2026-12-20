#include <bits/stdc++.h>
using namespace std;
int ans[10];
int main() {
	int n, f = 1;
	cin >> n;
	while(1) {
		while(n >= 10 && n % 10 != 9) {
			int i = n--;
			while(i) {
				ans[i%10] += f;
				i /= 10;
			}
		}
		if(n < 10) {
			for(int i=1; i<=n; i++)
				ans[i] += f;
			for(int i=0; i<=9; i++)
				cout << ans[i] << ' ';
			return 0;
		}
		n /= 10;
		ans[0] += f*n;
		for(int i=1; i<=9; i++)
			ans[i] += f * (n+1);
		f *= 10;
	}
}

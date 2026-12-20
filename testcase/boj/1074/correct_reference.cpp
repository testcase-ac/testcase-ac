#include <iostream>

using namespace std;

inline int twopow(int n) {return 1 << n;}
int solve(int n, int r, int c, int ans) {
	if(n == 0)
		return ans;
	int times = 0;
	if(r >= twopow(n-1)) {
		times += 2;
		r -= twopow(n-1);
	}
	if(c >= twopow(n-1)) {
		times += 1;
		c -= twopow(n-1);
	}
	return solve(n-1, r, c, ans+twopow(2*n-2)*times);
}
int main() {
	int n, r, c;
	cin >> n >> r >> c;
	cout << solve(n, r, c, 0);
}

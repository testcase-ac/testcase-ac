#include <bits/stdc++.h>
using namespace std;
int a[9];
vector<int> v;
void f(int d, int k) {
	if(k == 7) {
		if(accumulate(v.begin(), v.end(), 0) == 100) {
			sort(v.begin(), v.end());
			for(int i: v)
				cout << i << '\n';
			exit(0);
		}
		return;
	}
	if(d == 9) return;
	f(d+1, k);
	v.push_back(a[d]);
	f(d+1, k+1);
	v.pop_back();
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=0; i<9; i++) {
		cin >> a[i];
	}
	f(0, 0);
}

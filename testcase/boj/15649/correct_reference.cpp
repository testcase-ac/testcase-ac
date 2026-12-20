#include <bits/stdc++.h>
using namespace std;
int n, m;
bool mark[8];
vector<int> nums;
void rec(int cnt) {
	if(cnt == m) {
		for(int i: nums) cout << i+1 << ' ';
		cout << '\n';
		return;
	}
	for(int i=0; i<n; i++) {
		if(!mark[i]) {
			mark[i] = true;
			nums.push_back(i);
			rec(cnt+1);
			mark[i] = false;
			nums.pop_back();
		}
	}
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	rec(0);
}

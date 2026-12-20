#include <iostream>
#include <stdio.h>
#include <vector>
#include <algorithm>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

bool arr[25][25];
int n;

int dfs(int i, int j, int cnt) {
	arr[i][j] = false;
	if(i+1 < n && arr[i+1][j])
		cnt = dfs(i+1, j, cnt+1);
	if(i-1>=0 && arr[i-1][j])
		cnt = dfs(i-1, j, cnt+1);
	if(j+1 < n && arr[i][j+1])
		cnt = dfs(i, j+1, cnt+1);
	if(j-1>=0 && arr[i][j-1])
		cnt = dfs(i, j-1, cnt+1);
	return cnt;
}
int main() {
	string s;
	cin >> n;
	rep(i, n) {
		cin >> s;
		rep(j, n) {
			if(s[j] == '1')
				arr[i][j] = true;
		}
	}
	vector<int> ans;
	rep(i, n) {
		rep(j, n) {
			if(arr[i][j]) {
				ans.push_back(dfs(i, j, 1));
			}
		}
	}
	sort(ans.begin(), ans.end());
	cout << sz(ans) << '\n';
	for(int i: ans) {
		cout << i << '\n';
	}

}

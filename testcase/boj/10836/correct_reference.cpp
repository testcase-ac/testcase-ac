#include <bits/stdc++.h>
using namespace std;
int arr[700][700], m;
vector<pair<int, int>> ls;
int acc[1500];
pair<int, int> f(int i) {
	if(i < m)
		return {m-1-i, 0};
	return {0, i-m+1};
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> m >> n;
	for(int i=m-1; i>=0; i--)
		ls.push_back({i, 0});
	for(int i=1; i<m; i++)
		ls.push_back({0, i});
	while(n--) {
		int a, b, c;
		cin >> a >> b >> c;
		acc[a] += 1;
		acc[a+b] += 1;
	}
	for(int i=0; i<2*m-1; i++) {
		int r, c;
		tie(r, c) = ls[i];
		acc[i] = (i ? acc[i-1] : 0) + acc[i];
		arr[r][c] = acc[i]+1;
	}
	for(int i=1; i<m; i++) {
		for(int j=1; j<m; j++)
			arr[i][j] = max({arr[i-1][j], arr[i-1][j-1], arr[i][j-1]});
	}
	for(int i=0; i<m; i++) {
		for(int j=0; j<m; j++) {
			cout << arr[i][j] << ' ';
		}
		cout << '\n';
	}
}

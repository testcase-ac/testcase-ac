#include <iostream>
#include <unordered_map>
#define rep(i,n) for(int i=0;i<(n);i++)
using namespace std;
int mp[20000001];
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n;
	rep(i,n) {
		int inp;
		cin >> inp;
		mp[inp+10000000]++;
	}
	cin >> m;
	rep(i,m) {
		int inp;
		cin >> inp;
		cout << mp[inp+10000000] << ' ';
	}
}

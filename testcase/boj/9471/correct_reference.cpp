#include <bits/stdc++.h>
using namespace std;

vector<int> v;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		int tc, m;
		cin >> tc >> m;
		v = {1,1};
		while(1) {
			int s = (int)v.size();
			v.push_back((v[s-1]+v[s-2])%m);
			s = (int)v.size();
			if(v[s-2] == v[0] && v[s-1] == v[1]) {
				printf("%d %d\n", tc, s-2);
				break;
			}
		}
	}
}

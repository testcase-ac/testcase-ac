#include <iostream>
#include <vector>
#include <algorithm>

#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	rep(i, 3) {
		vector<int> v(4);
		rep(j, 4) cin >> v[j];
		sort(v.begin(), v.end());
		if(v[0] == 1) cout << 'E';
		else if(v[1] == 1) cout << 'A';
		else if(v[2] == 1) cout << 'B';
		else if(v[3] == 1) cout << 'C';
		else cout << 'D';
		cout << '\n';
	}
}

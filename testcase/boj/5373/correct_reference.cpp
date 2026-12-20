#include <bits/stdc++.h>
using namespace std;
char cur[55], nxt[55];
char color[]={'g','w','b','y','r','o'};
bool r;
void rot(vector<int> v) {
	int d = v.size() == 8 ? 2 : 3;
	if(r) reverse(v.begin(), v.end());
	for(int i=0; i<v.size(); i++) {
		nxt[v[(i+d)%v.size()]] = cur[v[i]];
	}
}

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin >> T;
	while(T--) {
		for(int i=0; i<6; i++) {
			for(int j=0; j<9; j++) {
				cur[i*9+j] = color[i];
			}
		}
		int n;
		cin >> n;
		string s;
		while(n--) {
			cin >> s;
			r = s[1] == '-';
			char c = s[0];
			memcpy(nxt, cur, sizeof nxt);
			if(c == 'L') {
				rot({0,1,2,5,8,7,6,3});
				rot({45,48,51,9,12,15,36,39,42,35,32,29});
			} else if(c == 'U') {
				rot({9,10,11,14,17,16,15,12});
				rot({51,52,53,18,21,24,38,37,36,8,5,2});
			} else if(c == 'R') {
				rot({18,19,20,23,26,25,24,21});
				rot({53,50,47,27,30,33,44,41,38,17,14,11});
			} else if(c == 'D') {
				rot({27,28,29,32,35,34,33,30});
				rot({47,46,45,0,3,6,42,43,44,26,23,20});
			} else if(c == 'F') {
				rot({36,37,38,41,44,43,42,39});
				rot({15,16,17,24,25,26,33,34,35,6,7,8});
			} else {
				rot({45,46,47,50,53,52,51,48});
				rot({29,28,27,20,19,18,11,10,9,2,1,0});
			}
			memcpy(cur, nxt, sizeof nxt);
		}
		for(int i=9; i<18; i++) {
			cout << cur[i];
			if(i%3 == 2) cout << '\n';
		}
	}
}

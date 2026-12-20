#include <bits/stdc++.h>
using namespace std;

int grid[8][8];
bool ok(int r, int c) {return 0 <= r && r < 8 && 0 <= c && c < 8;}
int main() {
	string k, s;
	int n;
	cin >> k >> s >> n;
	int kr = k[1]-'1', kc = k[0]-'A', sr = s[1]-'1', sc = s[0]-'A';
	grid[kr][kc] = 1;
	grid[sr][sc] = 2;
	map<string, pair<int, int>> mp;
	mp["R"] = {0,1};
	mp["L"] = {0,-1};
	mp["B"] = {-1,0};
	mp["T"] = {1,0};
	mp["RT"] = {1,1};
	mp["LT"] = {1,-1};
	mp["RB"] = {-1,1};
	mp["LB"] = {-1,-1};
	while(n--) {
		string dir;
		cin >> dir;
		auto pr = mp[dir];
		int tr = kr+pr.first, tc = kc+pr.second, ur = sr, uc = sc;
		if(tr == sr && tc == sc) ur += pr.first, uc += pr.second;
		if(!ok(tr, tc) || !ok(ur, uc)) continue;
		swap(grid[tr][tc], grid[kr][kc]);
		swap(grid[ur][uc], grid[sr][sc]);
		kr = tr, kc = tc, sr = ur, sc = uc;
	}
	printf("%c%d\n%c%d", kc+'A', kr+1, sc+'A', sr+1);	
}

#include <bits/stdc++.h>
using namespace std;
const int MX = 2001;
int par[MX*MX], setcnt, dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1}, n;
int f(int i) {return par[i] == i ? i : par[i] = f(par[i]);}
queue<pair<int,int>> que;

bool valid(int r, int c) {
	return 1 <= r && r <= n && 1 <= c && c <= n;
}
void join(int r, int c, int r2, int c2) {
	if(!valid(r, c) || !valid(r2, c2))
		return;
	int i = r*MX+c, j = r2*MX+c2;
	i = f(i);
	j = f(j);
	if(i == 0 || j == 0) return;
	if(i != j) {
		par[i] = j;
		setcnt--;
	}
}
void touch(int r, int c) {
	for(int t=0; t<4; t++) {
		int tr = r+dr[t], tc = c+dc[t];
		join(r, c, tr, tc);
	}
}

void init(int r, int c) {
	int i = r*MX+c;
	if(par[i]) return;
	par[i] = i;
	que.push({r, c});
	touch(r, c);
	setcnt++;
}
void expand(int r, int c, int r2, int c2) {
	if(!valid(r, c) || !valid(r2, c2)) return;
	init(r2, c2);
	join(r, c, r2, c2);
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int k;
	cin >> n >> k;
	for(int i=0; i<k; i++) {
		int r, c;
		cin >> r >> c;
		init(r, c);
		touch(r, c);
	}
	int ans = 0;
	while(1) {
		if(setcnt == 1)
			return !(cout << ans);
		ans++;
		//printf("at year %d\n", ans);
		int s = que.size();
		while(s--) {
			int r, c;
			tie(r, c) = que.front();
			que.pop();
			for(int t=0; t<4; t++) {
				int tr = r+dr[t], tc = c+dc[t];
				expand(r, c, tr, tc);
			}
		}
		//printf("  setcnt=%d\n", setcnt);
	}
}

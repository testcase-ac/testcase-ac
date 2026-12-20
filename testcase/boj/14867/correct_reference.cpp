#include <bits/stdc++.h>
using namespace std;
bool seen[4][100001];
int a, b, c, d;
bool get(int x, int y) {
	if(!x && seen[0][y]) return 1;
	if(!y && seen[1][x]) return 1;
	if(x == a && seen[2][y]) return 1;
	if(y == b && seen[3][x]) return 1;
	return 0;
}
void st(int x, int y) {
	if(!x) seen[0][y] = 1;
	if(!y) seen[1][x] = 1;
	if(x == a)  seen[2][y] = 1;
	if(y == b) seen[3][x] = 1;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> a >> b >> c >> d;
	if(c != a && c && d != b && d)
		return !(cout << -1);
	queue<pair<int, int>> que({{0,0}});
	int t = 0;
	seen[0][0] = seen[1][0] = 1;
	while(!que.empty()) {
		int s = que.size();
		while(s--) {
			int x, y;
			tie(x, y) = que.front();
			que.pop();
			if(x == c && y == d)
				return !(cout << t);
			vector<pair<int, int>> v = {{a, y}, {0, y}, {x, b}, {x, 0}, {x+y-min(b, x+y),min(b, x+y)}, {min(a,x+y), x+y-min(a,x+y)}};
			for(auto pr: v) {
				int tx, ty;
				tie(tx, ty) = pr;
				if(get(tx, ty))
					continue;
				st(tx, ty);
				que.push({tx, ty});
			}	
		}
		t++;
	}
	cout << -1;
}

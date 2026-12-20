#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;
int c, r, k;
inline bool valid(int x, int y) {
	return x>=1 && y>=1 && x <=c && y <=r;
}
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> c >> r >> k;
	int arr[c+1][r+1] = {};
	int x = 1, y = 1, dx = 0, dy = 1, cnt = 1;
	arr[x][y] = cnt;
	while(cnt <= c*r) {
		if(cnt == k) return !printf("%d %d",x ,y);
		if(!valid(x+dx, y+dy) || arr[x+dx][y+dy]) {
			if(dx == 0)
				swap(dx, dy);
			else
				swap(dx, dy), dx *= -1, dy *= -1;
		}
		x += dx, y += dy, cnt++;
		arr[x][y] = cnt;
	}
	cout << 0;
}

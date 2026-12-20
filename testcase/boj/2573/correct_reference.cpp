#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
#define MAXN 300
int R, C;
int arr[MAXN][MAXN], reduceby[MAXN][MAXN];
bool visited[MAXN][MAXN];
int dr[] = {0,0,1,-1}, dc[] = {1,-1,0,0};
inline int isvalid(int r, int c) { return r >=0 && c>=0 && r<R && c<C; }
void dfs(int r, int c) {
	rep(i, 4) {
		int tr = r+dr[i], tc = c+dc[i];
		if(isvalid(tr, tc) && arr[tr][tc] && !visited[tr][tc]) {
			visited[tr][tc] = true;
			dfs(tr, tc);
		}
	}
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int iceblock = 0, t = 0;
	cin >> R >> C;
	rep(r, R) {
		rep(c, C) {
			cin >> arr[r][c];
			if(arr[r][c])
				iceblock++;
		}		
	}
	while(++t && iceblock) {
		set0(reduceby);
		set0(visited);
		rep(r, R) {
			rep(c, C) {
				if(arr[r][c]) {
					rep(i, 4) {
						int tr = r+dr[i], tc = c+dc[i];
						if(isvalid(tr,tc) && arr[tr][tc] == 0) {
							reduceby[r][c]++;
						}
					}
				}
			}
		}
		rep(r, R) {
			rep(c, C) {
				if(arr[r][c]) {
					arr[r][c] = max(0, arr[r][c]-reduceby[r][c]);
					if(!arr[r][c])
						iceblock--;
				}
			}
		}
		bool dfsed = false;
		rep(r, R) {
			rep(c, C) {
				if(arr[r][c] && !visited[r][c]) {
					if(dfsed)
						return !(cout << t);
					dfsed = true;
					visited[r][c] = true;
					dfs(r, c);
				}
			}
		}

	}
	cout << 0;
}

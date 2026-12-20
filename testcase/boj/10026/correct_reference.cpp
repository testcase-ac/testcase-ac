#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};

int isvalid(int r, int c, int n) {
	return r >= 0 && r < n && c >= 0 && c < n;
}

int areacnt(vector<string> &arr, vector<vector<char>> kinds, vector<char> walls={}) {
	/*
	Assumption: 1)The array is square
	arr: the array to traverse.
	kinds: the vector of vector of char(element of string).
	Each vector in kinds represents an equivalance class, i.e. All char in one vector are considered equal.
	*/
	int n = sz(arr);
	bool pushed[n][n]; set0(pushed);
	if(sz(walls)) {
		rep(i, n) {
			rep(j, n) {
				for(auto e: walls) {
					if(e == arr[i][j]) {
						pushed[i][j] = true;
						break;
					}
				}
			}
		}		
	}
	int ret = 0;
	rep(r, n) {
		rep(c, n) {
			if(!pushed[r][c]) {
				//printf("at r=%d, c=%d ret++\n", r, c);
				ret++;
				queue<pair<int,int>> que;
				pushed[r][c] = true;
				que.emplace(r, c);
				int ec = -1;
				rep(i, sz(kinds)) {
					if(find(kinds[i].begin(), kinds[i].end(), arr[r][c]) != kinds[i].end()){
						ec = i;
						goto out;
					}
				}
				out:;
				while(!que.empty()) {
					auto q = que.front();
					que.pop();
					rep(i, 4) {
						int tr = q.first+dr[i], tc = q.second+dc[i];
						if(isvalid(tr, tc, n) && !pushed[tr][tc] && find(kinds[ec].begin(), kinds[ec].end(), arr[tr][tc]) != kinds[ec].end()) {
							//printf("tr=%d, tc=%d pushed\n", tr, tc);
							pushed[tr][tc] = true;
							que.emplace(tr, tc);
						}
					}
				}
			}
		}
	}
	return ret;
}

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<string> arr(n);
	rep(i, n) cin >> arr[i];
	int ans1 = areacnt(arr, {{'R'},{'G'},{'B'}});
	//printf("start ans2");
	int ans2 = areacnt(arr, {{'R','G'}, {'B'}});
	printf("%d %d\n", ans1, ans2);

}

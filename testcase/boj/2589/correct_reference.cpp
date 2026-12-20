#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
int di[] = {1,-1,0,0};
int dj[] = {0,0,1,-1};
int n, m;
inline bool isvalid(int i, int j) {
	return i >= 0 && j >= 0 && i < n && j < m;
}
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	cin >> n >> m;
	string str;
	int arr[n][m];
	rep(i, n){
		cin >> str;
		rep(j, m) {
			arr[i][j] = (str[j] == 'L' ? 0 : 1);
		}
	}
	bool visited[n][m];
	int maxans = 0;
	rep(i, n) {
		rep(j, m) {
			if(!arr[i][j]) {
				set0(visited);
				queue<pair<int,int>> que;
				que.emplace(i, j);
				visited[i][j] = true;
				int tempans = -1;
				while(!que.empty()) {
					int cnt = sz(que);
					while(cnt--) {
						auto lastpop = que.front();
						que.pop();
						rep(k, 4) {
							int ti = lastpop.first+di[k], tj = lastpop.second+dj[k];
							if(isvalid(ti, tj) && !arr[ti][tj] && !visited[ti][tj]) {
								visited[ti][tj] = true;
								que.emplace(ti, tj);
							}
						}
					}
					tempans++;
				}
				maxans = max(tempans, maxans);
			}
		}
	}
	cout << maxans;
}

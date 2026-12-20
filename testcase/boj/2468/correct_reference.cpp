#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <stack>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

inline int isvalid(int i, int j, int n) {
	return (i < n && i >= 0 && j < n && j >= 0);
}

int dxarr[] = {1, 0, -1, 0};
int dyarr[] = {0, 1, 0, -1};
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n, maxh=0;
	cin >> n;
	int arr[n][n]; set0(arr);
	rep(i, n) {
		rep(j, n) {
			cin >> arr[i][j];
			maxh = max(arr[i][j], maxh);
		}
	}
	int ans = 1;
	for(int h=1; h<maxh; h++) {
		int tempans = 0;
		bool visited[n][n]; set0(visited);
		rep(i, n) {
			rep(j, n) {
				if(arr[i][j] <= h) visited[i][j] = true;
			}
		}
		rep(i, n) {
			rep(j, n) {
				if(!visited[i][j]) {
					tempans++;
					stack<pair<int,int>> stk;
					stk.emplace(i, j);
					visited[i][j] = true;
					while(!stk.empty()) {
						auto visiting = stk.top();
						stk.pop();
						int vi=visiting.first, vj=visiting.second;
						int x, y;
						rep(k, 4) {
							x = vi+dxarr[k];
							y = vj+dyarr[k];
							if(isvalid(x, y, n) && !visited[x][y]) {
								visited[x][y] = true;
								stk.emplace(x, y);
							}
						}
					}
				}

			}
		}
		ans = max(ans, tempans);
	}
	cout << ans;
}

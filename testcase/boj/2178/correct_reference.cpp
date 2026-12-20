#include <iostream>
#include <stdio.h>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

typedef struct pos {
	int x, y;
	pos(int a, int b) {
		x = a;
		y = b;
	};
} pos;

int main() {
	string s;
	int n, m;
	cin >> n >> m;
	vector<vector<int>> arr(n, vector<int>(m));
	rep(i, n) {
		cin >> s;
		rep(j, m)
			arr[i][j] = (s[j] - '0');
	}

	queue<pos> posQue;
	posQue.emplace(0, 0);
	arr[0][0] = 0;
	int depth = 1;
	while(!posQue.empty()) {
		int queueSize = sz(posQue);
		rep(i, queueSize) {
			pos visiting = posQue.front();
			posQue.pop();
			if(visiting.x + 1 == n && visiting.y + 1 == m) {
				cout << depth;
				return 0;
			}
			if(visiting.x - 1 >= 0 && arr[visiting.x - 1][visiting.y]) {
				posQue.emplace(visiting.x - 1, visiting.y);
				arr[visiting.x - 1][visiting.y] = 0;
			}
			if(visiting.x + 1 < n && arr[visiting.x + 1][visiting.y]) {
				posQue.emplace(visiting.x + 1, visiting.y);
				arr[visiting.x + 1][visiting.y] = 0;
			}
			if(visiting.y - 1 >= 0 && arr[visiting.x][visiting.y - 1]) {
				posQue.emplace(visiting.x, visiting.y - 1);
				arr[visiting.x][visiting.y - 1] = 0;
			}
			if(visiting.y + 1 < m && arr[visiting.x][visiting.y + 1]) {
				posQue.emplace(visiting.x, visiting.y + 1);
				arr[visiting.x][visiting.y + 1] = 0;
			}
		}
		depth++;
	}

}

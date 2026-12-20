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
#define MAXN 1000001

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int f, s, g, u, d;
	cin >> f >> s >> g >> u >> d;
	bool went[MAXN]; set0(went);
	queue<int> que;
	int times = 0;
	que.push(s);
	went[s] = true;
	while(!que.empty()) {
		int quesize = sz(que);
		while(quesize--) {
			int p = que.front();
			que.pop();
			if(p == g) return !(cout << times);
			if(p+u<=f && !went[p+u]) {
				went[p+u] = true;
				que.push(p+u);
			}
			if(p-d>=1 && !went[p-d]) {
				went[p-d] = true;
				que.push(p-d);
			}
		}
		times++;
	}
	cout << "use the stairs";
}

#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n'
#define ldb long double
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, length, limit;
	cin >> n >> length >> limit;
	int t = 1;
	int arr[n];
	rep(i,n) cin >> arr[i];
	int next = 0;
	int currw = 0;
	queue<pair<int,int>> que;
	while(next < n) {
		if(currw + arr[next] <= limit) {
			que.emplace(arr[next], t);
			currw += arr[next];
			t++;
			next++;
			if(t - que.front().second == length) {
				currw -= que.front().first;
				que.pop();
			}
		} else {
			t = que.front().second + length;
			currw -= que.front().first;
			que.pop();
		}
	}
	while(sz(que) > 1) que.pop();
	if(sz(que)) t = que.front().second + length;
	cout << t;

}

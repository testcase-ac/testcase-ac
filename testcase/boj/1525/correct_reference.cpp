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
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;
vector<int> adj[9];
int hashv(const vector<int> &arr) {
	int ret = 0;
	rep(i,9) {
		ret *= 9;
		ret += arr[i];
	}
	return ret;
}
int unhash(int v, vector<int> &arr) {
	int zeropos = -MOD;
	for(int i=8; i>=0; i--) {
		arr[i] = v % 9;
		v /= 9;
		if(!arr[i])
			zeropos = i;
	}
	return zeropos;
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	rep(i,9) {
		if(i+3<9) adj[i].push_back(i+3);
		if(i-3>=0) adj[i].push_back(i-3);
		if(i%3!=0) adj[i].push_back(i-1);
		if(i%3!=2) adj[i].push_back(i+1);
	}
	vector<int> state = {1,2,3,4,5,6,7,8,0};
	int goal = hashv(state);
	rep(i,9) cin >> state[i];
	int v = hashv(state);
	if(v == goal) return !(cout << 0);
	set<int> seen = {v};
	queue<int> que;
	que.push(v);
	int t = 1;
	while(!que.empty()) {
		int s = sz(que);
		while(s--) {
			int q = que.front();
			que.pop();
			int z = unhash(q, state);
			for(int a: adj[z]) {
				swap(state[a], state[z]);
				v = hashv(state);
				if(seen.find(v) == seen.end()) {
					if(v == goal) return !(cout << t);
					que.push(v);
					seen.insert(v);
				}
				swap(state[a], state[z]);
			}
		}
		t++;
	}
	cout << -1;
}

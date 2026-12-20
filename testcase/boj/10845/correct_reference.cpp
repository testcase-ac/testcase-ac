#include <iostream>
#include <stdio.h>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	queue<int> qu;
	int temp, n;
	string cmd;
	cin >> n;
	while(n--) {
		cin >> cmd;
		if(cmd == "push") {
			cin >> temp;
			qu.push(temp);
		} else if (cmd == "pop") {
			if(qu.empty()) {
				cout << -1 << '\n';
				continue;
			}
			temp = qu.front();
			qu.pop();
			cout << temp << '\n';
		} else if (cmd == "size") {
			cout << sz(qu) << '\n';
		} else if (cmd == "empty") {
			cout << (qu.empty() ? 1 : 0) << '\n';
		} else if (cmd == "front"){
			cout << (qu.empty() ? -1 : qu.front()) << '\n';
		} else { // back
			cout << (qu.empty() ? -1 : qu.back()) << '\n';
		}
	}
}

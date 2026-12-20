#include <iostream>
#include <stdio.h>
#include <vector>
#include <queue>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	int n, m;
	cin >> n >> m;
	queue<int> pplQue;
	for(int i=1; i<=n; i++) {
		pplQue.push(i);
	}
	cout << '<';
	while(!pplQue.empty()) {
		rep(i, m-1) {
			pplQue.push(pplQue.front());
			pplQue.pop();
		}
		cout << pplQue.front();
		pplQue.pop();
		if(!pplQue.empty()) cout << ", ";
	}
	cout << '>';

}

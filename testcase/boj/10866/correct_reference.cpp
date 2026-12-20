#include <iostream>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <vector>
#include <deque>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	deque<int> deq;
	int t;
	int temp;
	cin >> t;
	string cmd;
	while(t--) {
		cin >> cmd;
		if(cmd == "push_front") {
			cin >> temp;
			deq.push_front(temp);
		} else if(cmd == "push_back") {
			cin >> temp;
			deq.push_back(temp);
		} else if(cmd == "pop_front") {
			if(deq.empty()) {
				cout << "-1\n";
				continue;
			}
			temp = deq.front();
			cout << temp << '\n';
			deq.pop_front();
		} else if(cmd == "pop_back") {
			if(deq.empty()) {
				cout << "-1\n";
				continue;
			}
			temp = deq.back();
			cout << temp << '\n';
			deq.pop_back();
		} else if(cmd == "size") {
			cout << deq.size() << '\n';
		} else if(cmd == "empty") {
			cout << (deq.empty() ? 1 : 0) << '\n';
		} else if(cmd == "front") {
			if(deq.empty()) {
				cout << "-1\n";
				continue;
			}			
			cout << deq.front() << '\n';
		} else if(cmd == "back") {
			if(deq.empty()) {
				cout << "-1\n";
				continue;
			}
			cout << deq.back() << '\n';
		} 
	}
}

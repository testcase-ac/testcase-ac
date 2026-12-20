#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include <set>
#include <cassert>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	set<string> s;
	string name, type;
	rep(i, n) {
		cin >> name >> type;
        assert(name.size() <= 5);
		if(type == "enter")
			s.insert(name);
		else
			s.erase(name);
	}
	for(auto it=s.rbegin(); it!=s.rend(); it++) {
		cout << *it << '\n';
	}
}

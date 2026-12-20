#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include <map>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, m;
	cin >> n >> m;
	map<string, int> nametonum;
	vector<string> numtoname(n+1);
	string input;
	rep(i, n) {
		cin >> input;
		nametonum[input] = i+1;
		numtoname[i+1] = input;  // ??? input???
	}
	rep(i, m) {
		cin >> input;
		if(isdigit(input[0])) {
			cout << numtoname[stoi(input)] << '\n';
		} else {
			cout << nametonum[input] << '\n';
		}
	}
}

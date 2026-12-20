#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

#define MAXSIZE 6
using namespace std;

int k;

void rec(vector<int>& arr, vector<int>& ind) {
	if(sz(ind) == MAXSIZE) {
		for(int i: ind) cout << arr[i] << ' ';
		cout << '\n';
	}
	int i = (ind.empty() ? 0: ind.back()+1);
	for(;i<k;i++) {
		ind.push_back(i);
		rec(arr, ind);
		ind.pop_back();
	}
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	while(1) {
		cin >> k;
		if(k == 0) break;
		vector<int> arr(k);
		rep(i, k) cin >> arr[i];
		vector<int> ind;
		rec(arr, ind);
		cout << '\n';
	}
}

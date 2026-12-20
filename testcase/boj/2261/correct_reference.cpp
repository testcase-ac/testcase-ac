#include <iostream>
#include <math.h>
#include <algorithm>
#include <vector>

#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

pair<int,int> arr[100000];

inline int sq(int i){return i*i;}

int dist(int i, int j) {
	return sq(arr[i].first-arr[j].first) + sq(arr[i].second-arr[j].second);
}

int distp(int i, int j, vector<pair<int,int>> &v) {
	return sq(v[i].first-v[j].first) + sq(v[i].second-v[j].second);
}
int solve_brute(int l, int r) {
	int ret = 1e9;
	for(int i=l; i<r; i++) {
		for(int j=l; j<r; j++) {
			if(i==j) continue;
			ret = min(ret, dist(i,j));
		}
	}
	return ret;	
}
int solve(int l, int r) {
	if(r - l <= 50)
		return solve_brute(l, r);
	int lmin = solve(l, (r+l)/2), rmin = solve((r+l)/2, r);
	int tmin = min(lmin, rmin);
	int basex = arr[(r+l)/2].first;
	vector<pair<int,int>> partial;
	for(int i=l; i<r; i++) {
		if(abs(arr[i].first-basex) < sqrt(tmin))  // ?? tmin is not horizontal dist  
			partial.push_back(arr[i]);
	}
	int ret = tmin;
	sort(partial.begin(), partial.end(), [](pair<int,int> &a, pair<int,int> &b){return a.second<b.second;});
	for(int i=0; i<sz(partial); i++) {
		for(int j=i+1; j<sz(partial); j++) {
			if(partial[j].second - partial[i].second > sqrt(ret)) break;
			ret = min(ret, distp(i,j,partial));
		}
	}
	return ret;
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	rep(i,n) cin >> arr[i].first >> arr[i].second;
	sort(arr, arr+n);
	rep(i,n-1) {
		if(arr[i] == arr[i+1])
			return !(cout << 0);
	}
	cout << solve(0, n);
}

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

struct comp1 {
	bool operator() (const pair<int,int> &a, const pair<int,int> &b) const {
		return a.second > b.second;
	}
};
struct comp2 {
	bool operator() (const pair<int,int> &a, const pair<int,int> &b) const {
		return a.first > b.first;
	}
};
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, d;
	cin >> n;
	pair<int,int> arr[n];
	rep(i,n) {
		cin >> arr[i].first >> arr[i].second;
		if(arr[i].first > arr[i].second)
			swap(arr[i].first, arr[i].second);
	}
	cin >> d;
	sort(arr, arr+n);
	int ans = 0;
	priority_queue<pair<int,int>, vector<pair<int,int>>, comp1> pq1;
	priority_queue<pair<int,int>, vector<pair<int,int>>, comp2> pq2;
	int pq1ptr = 0, next = 0;
	while(next < n) {
		int Lstart = arr[next].first;
		while(next < n && arr[next].first == Lstart)
			next++;
		while(pq1ptr < n && arr[pq1ptr].first <= Lstart + d) {
			pq1.push(arr[pq1ptr++]);
		}
		while(!pq1.empty() && pq1.top().second <= Lstart + d) {
			pq2.push(pq1.top());
			pq1.pop();
		}
		while(!pq2.empty() && pq2.top().first < Lstart) {
			pq2.pop();
		}
		ans = max(ans, sz(pq2));
	}
	cout << ans;
}

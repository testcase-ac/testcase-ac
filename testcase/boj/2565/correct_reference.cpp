#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<pair<int,int>> arr(n);
	rep(i, n)
		cin >> arr[i].first >> arr[i].second;
	sort(arr.begin(), arr.end());
	vector<int> lis(n);
	lis[0] = 1;
	for(int i=1; i<n; i++) {
		lis[i] = 1;
		for(int j=0; j<i; j++) {
			if(arr[i].second > arr[j].second)
				lis[i] = max(lis[i], lis[j]+1);
		}
	}
	cout << n - *max_element(lis.begin(), lis.end());
}

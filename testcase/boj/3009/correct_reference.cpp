#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	pair<int,int> arr[3];
	rep(i, 3) {
		cin >> arr[i].first >> arr[i].second;
	}
	sort(arr, arr+3);
	if(arr[0].first == arr[1].first) {
		cout << arr[2].first << ' ';
		if(arr[2].second == arr[0].second)
			cout << arr[1].second;
		else
			cout << arr[0].second;
	}
	else {
		cout << arr[0].first << ' ';
		if(arr[0].second == arr[1].second)
			cout << arr[2].second;
		else
			cout << arr[1].second;
	}
}

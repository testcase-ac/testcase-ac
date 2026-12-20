#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <deque>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))
#define deb(v) cout << #v << ':' << v

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, l;
	cin >> n >> l;
	vector<int> arr(n);
	deque<int> dq;
	rep(i, n) {
		cin >> arr[i];
		while(!dq.empty() && arr[dq.back()] > arr[i]) dq.pop_back();
		while(!dq.empty() && dq.front() <= i-l) dq.pop_front();
		dq.push_back(i);
		cout << arr[dq.front()] << ' ';
	}
}

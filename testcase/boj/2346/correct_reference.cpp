#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <functional>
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
#define def function
#define deb(v) cout << #v << ':' << v << '\n';
#define ldb long double
using namespace std;

int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	vector<pair<int,int>> arr(n);
	rep(i,n) {
		cin >> arr[i].first;
		arr[i].second = i;
	}
	int now = 0;
	while(1) {
		//printf("current length=%d:", sz(arr));
		int disp = arr[now].first;
		//printf("now at %d, disp is %d, ", now, disp);
		cout << arr[now].second+1 << ' ';
		arr.erase(arr.begin()+now);
		if(arr.empty()) break;
		if(disp > 0) disp--, disp %= sz(arr);
		if(disp < 0) disp = (sz(arr)-(-disp%sz(arr)))%sz(arr) ;
		now = (now + sz(arr) + disp) % sz(arr);
		//printf("moved to %d\n", now);
	}
}

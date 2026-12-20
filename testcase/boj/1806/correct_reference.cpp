#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, s;
	cin >> n >> s;
	int arr[n];
	rep(i,n) cin >> arr[i];
	int r = 0, sum = 0, ans = 2*n;
	for(int l=0; l<n; sum-=arr[l++]) {
		while(r < n && sum < s)
			sum += arr[r++];
		if(sum >= s) ans = min(r-l, ans);
	}
	cout << (ans > n ? 0 : ans);
}

#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	string a, b;
	vector<int> ans;
	cin >> a >> b;
	int carry = 0, i = sz(a)-1, j = sz(b)-1;
	while(i >= 0 && j >= 0) {
		int p = (a[i]-'0')+(b[j]-'0')+carry;
		carry = (p>=2);
		ans.push_back(p%2);
		i--, j--;
	}
	while(i >= 0) {
		int p = (a[i]-'0')+carry;
		carry = (p>=2);
		ans.push_back(p%2);
		i--;
	}
	while(j >= 0) {
		int p = (b[j]-'0')+carry;
		carry = (p>=2);
		ans.push_back(p%2);
		j--;
	}
	if(carry) ans.push_back(1);
	reverse(ans.begin(), ans.end());
	bool nz = false;
	for(int v: ans) {
		if(v) nz = true;
		if(!v && !nz) continue;
		cout << v;
	}
	if(!nz) cout << 0;
}

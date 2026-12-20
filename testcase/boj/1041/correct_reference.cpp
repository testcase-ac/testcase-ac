#include <bits/stdc++.h>
using namespace std;
vector<tuple<int,int,int>> threes = {{0,1,2},{0,1,3},{0,3,4},{0,2,4},{5,1,3},{5,1,2},{5,2,4},{5,3,4}};
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	ll n;
	cin >> n;
	int a[6];
	for(int i=0; i<6; i++)
		cin >> a[i];
	if(n == 1)
		return !(cout << accumulate(a, a+6, 0) - *max_element(a, a+6));
	int mx[3] = {9999, 9999, 9999};
	ll c[3];
	mx[0] = *min_element(a, a+6);
	for(int i=0; i<6; i++) {
		for(int j=i+1; j<6; j++) {
			if(j == 5-i) continue;
			mx[1] = min(mx[1], a[i]+a[j]);
		}
	}
	for(auto pr: threes) {
		int x, y, z;
		tie(x, y, z) = pr;
		mx[2] = min(mx[2], a[x]+a[y]+a[z]);
	}
	c[2] = 8;
	c[1] = (n-2)*12;
	c[0] = (n-2)*(n-2)*6;
	c[2] -= 4;
	c[1] += 4;
	c[1] -= (n-2)*4;
	c[0] += (n-2)*4;
	c[0] -= (n-2)*(n-2);
	cout << (c[2]*mx[2]+c[1]*mx[1]+c[0]*mx[0]);
}

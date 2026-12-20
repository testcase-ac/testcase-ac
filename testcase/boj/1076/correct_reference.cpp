#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <algorithm>
#include <vector>
#include <map>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	map<string, ll> colormap;
	colormap["black"] = 0;
	colormap["brown"] =	1;
	colormap["red"] = 2;
	colormap["orange"] = 3;
	colormap["yellow"] = 4;
	colormap["green"] =	5;
	colormap["blue"] = 6;
	colormap["violet"] = 7;
	colormap["grey"] = 8;
	colormap["white"] =	9;
	string a, b, c;
	cin >> a >> b >> c;
	ll val = colormap[a] * 10 + colormap[b];
	rep(i, colormap[c]) val *= 10;
	cout << val;
}

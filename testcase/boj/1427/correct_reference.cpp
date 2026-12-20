#include <iostream>
#include <stdio.h>
#include <vector>
#include <algorithm>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;



int main() {
	string str;
	cin >> str;
	sort(str.begin(), str.end());
	for(int i=sz(str)-1; i>=0; i--)
		cout << str[i];

}

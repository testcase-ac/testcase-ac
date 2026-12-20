#include <bits/stdc++.h>
using namespace std;

const int MX = 1e6+2;
void getpi(string &p, vector<int> &pi) {
    int n = p.size();
    pi.resize(n);
    int j = 0;
    for(int i=1; i<n; i++) {
        while(j && p[j] != p[i])
            j = pi[j-1];
        if(p[j] == p[i])
            j++;
        pi[i] = j;
    }
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int l;
	string s;
	cin >> l >> s;
	vector<int> pi;
	getpi(s, pi);
	cout << l - pi.back();
}

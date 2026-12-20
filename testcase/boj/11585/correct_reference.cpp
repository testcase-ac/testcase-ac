#include <bits/stdc++.h>
using namespace std;
#define int long long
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

void KMP(string &t, string &p, vector<int> &ans) {
    vector<int> pi;
    getpi(p, pi);
    int n = t.size(), m = p.size(), j = 0;
    for(int i=0; i<n; i++) {
        while(j && p[j] != t[i])
            j = pi[j-1];
        if(p[j] == t[i])
            j++;
        if(j == m) {
            ans.push_back(i-m+1);
            j = pi[m-1];
        }
    }
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	string a, b;
	for(int i=0; i<n; i++) {
		char c;
		cin >> c;
		a.push_back(c);
	}
	for(int i=0; i<n; i++) {
		char c;
		cin >> c;
		b.push_back(c);
	}
	b += b.substr(0, b.size()-1);
	vector<int> ans;
	KMP(b, a, ans);
	int x = ans.size(), y = a.size();
	int g = gcd(x, y);
	printf("%lld/%lld\n", x/g, y/g);
}

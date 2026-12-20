#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	set<string> st;
	string s, t;
	cin >> s;
	int n = s.size();
	for(int i=0; i<n; i++) {
		t.clear();
		for(int j=i; j<n; j++) {
			t.push_back(s[j]);
			st.insert(t);
		}
	}
	cout << st.size();
}

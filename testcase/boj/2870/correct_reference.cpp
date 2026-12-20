#include <bits/stdc++.h>
using namespace std;

bool f(string& a, string& b) {
	if(a.size() != b.size())
		return a.size() < b.size();
	for(int i=0; i<a.size(); i++) {
		if(a[i] != b[i])
			return a[i] < b[i];
	}
	return 0;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	vector<string> v;
	while(n--) {
		string s;
		cin >> s;
		int i = 0, j = 0;
		while(i < s.size()) {
			while(i < s.size() && !isdigit(s[i]))
				i++;
			j = i;
			while(j < s.size() && isdigit(s[j]))
				j++;
			if(i != j) {
				while(s[i] == '0' && i != j-1)
					i++;
				string found = s.substr(i, j-i);
				v.push_back(found);
			}
			i = j;
		}
	}
	sort(v.begin(), v.end(), f);
	for(auto &s: v)
		cout << s << '\n';
}

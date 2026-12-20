#include <bits/stdc++.h>
using namespace std;


int parse(string &s, int i) {
	if(i == s.size()) return 0;
	if(i+1 < s.size()) {
		string sub = s.substr(i, 2);
		if(sub == "IV") return 4+parse(s, i+2);
		else if(sub == "IX") return 9+parse(s, i+2);
		else if(sub == "XL") return 40+parse(s, i+2);
		else if(sub == "XC") return 90+parse(s, i+2);
		else if(sub == "CD") return 400+parse(s, i+2);
		else if(sub == "CM") return 900+parse(s, i+2);
	}
	switch(s[i]) {
		case 'I':
		return 1+parse(s, i+1);
		case 'V':
		return 5+parse(s, i+1);
		case 'X':
		return 10+parse(s, i+1);
		case 'L':
		return 50+parse(s, i+1);
		case 'C':
		return 100+parse(s, i+1);
		case 'D':
		return 500+parse(s, i+1);
		case 'M':
		return 1000+parse(s, i+1);
	}
	assert(0);
}
void append(string &s, string ap, int &v, int diff) {
	while(v >= diff) {
		v -= diff;
		s += ap;
	}
}
string convert(int x) {
	if(x == 0) return "";
	string ret;
	append(ret, "M", x, 1000);
	append(ret, "CM", x, 900);
	append(ret, "D", x, 500);
	append(ret, "CD", x, 400);
	append(ret, "C", x, 100);
	append(ret, "XC", x, 90);
	append(ret, "L", x, 50);
	append(ret, "XL", x, 40);
	append(ret, "X", x, 10);
	append(ret, "IX", x, 9);
	append(ret, "V", x, 5);
	append(ret, "IV", x, 4);
	append(ret, "I", x, 1);
	return ret;
}
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string a, b;
	cin >> a >> b;
	int s = parse(a, 0) + parse(b, 0);
	cout << s << '\n' << convert(s);
}

#include <bits/stdc++.h>
using namespace std;
int p;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	string s;
	cin >> s;
	int n = s.size();
	int i = 0, j = 0;
	while(i < n) {
		if(s[i] == '.') {
			i++;
			continue;
		} else {
			j = i;
			while(j < n && s[j] == 'X')
				j++;
			if((j - i) % 2)
				return !(cout << -1);
			int t = (j-i)/4*4;
			while(t--)
				s[i+t] = 'A';
			t = (j-i)%4;
			while(t--)
				s[j-t-1] = 'B';
			i = j;
		}
	}
	cout << s;
}

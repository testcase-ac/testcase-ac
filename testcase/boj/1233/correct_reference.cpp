#include <bits/stdc++.h>
using namespace std;

int cnt[200];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int a, b, c;
	cin >> a >> b >> c;
	for(int i=1; i<=a; i++) {
		for(int j=1; j<=b; j++) {
			for(int k=1; k<=c; k++) {
				cnt[i+j+k]++;
			}
		}
	}
	cout << max_element(cnt, cnt+101) - cnt;
}

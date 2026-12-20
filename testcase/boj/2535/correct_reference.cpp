#include <bits/stdc++.h>
using namespace std;
struct st {
	int a, b, s;
	bool operator< (st& t) {
		return s > t.s;
	}
};
int main() {
	int n;
	cin >> n;
	st arr[n];
	for(int i=0; i<n; i++)
		cin >> arr[i].a >> arr[i].b >> arr[i].s;
	sort(arr, arr+n);
	int cnt[n+1] = {}, k = 0;
	for(int i=0; i<n; i++) {
		if(cnt[arr[i].a] == 2) continue;
		if(k == 3) break;
		cnt[arr[i].a]++;
		k++;
		cout << arr[i].a << ' ' << arr[i].b << '\n';		
	}
}

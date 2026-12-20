#include <bits/stdc++.h>
using namespace std;
int n, m, acc[1000];
string arr[1000];
vector<int> v;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	cin >> n >> m;
	for(int i=0; i<n; i++)
		cin >> arr[i];
	sort(arr, arr+n);
	int ans = 0;
	for(int j=0; j<m; j++) {
		int cnt[4] = {};
		for(int i=0; i<n; i++) {
			switch(arr[i][j]) {
				case 'A':
				cnt[0]++;
				break;
				case 'C':
				cnt[1]++;
				break;
				case 'G':
				cnt[2]++;
				break;
				case 'T':
				cnt[3]++;
			}
		}
		auto ptr = max_element(cnt, cnt+4);
		int k = ptr - cnt;
		ans += n - *ptr;
		cout << (k < 2 ? (k == 0 ? 'A' : 'C') : (k == 2 ? 'G' : 'T'));
	}
	cout << '\n' << ans;
}

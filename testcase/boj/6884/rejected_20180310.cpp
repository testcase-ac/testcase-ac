#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MX = 1e8+1;
bool sieve[MX];
int arr[10000];
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	for(int i=2; i*i<MX; i++) {
		if(!sieve[i]) {
			for(int j=i*i; j<MX; j+=i)
				sieve[j] = 1;
		}
	}
	int t;
	cin >> t;
	for(int a=0; a<t; a++) {
		int n;
		cin >> n;
		for(int i=0; i<n; i++) {
			cin >> arr[i];
		}
		int l = 0, r = INT_MAX;
		for(int i=0; i<n; i++) {
			int s = arr[i];
			for(int j=i+1; j<n; j++) {
				s += arr[j];
				if(!sieve[s]) {
					if(r-l > j-i) {
						r = j;
						l = i;
					}
					break;
				}
			}
		}
		if(r == INT_MAX)
			cout << "This sequence is anti-primed.\n";
		else {
			cout << "Shortest primed subsequence is length " << (r-l+1) << ": ";
			for(int i=l; i<=r; i++) {
				cout << arr[i] << ' ';
			}
			cout << '\n';
		}
	}
}
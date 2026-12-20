#include <bits/stdc++.h>
using namespace std;

int comp(int *a) {
	int ret = 0;
	for(int i=0; i<5; i++) {
		for(int j=i+1; j<5; j++) {
			for(int k=j+1; k<5; k++) {
				ret = max(ret, (a[i]+a[j]+a[k])%10);
			}
		}
	}
	return ret;
}
int arr[5];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int ans = 0, ansi = 0;
	for(int i=0; i<n; i++) {
		for(int j=0; j<5; j++) {
			cin >> arr[j];
		}
		if(comp(arr) >= ans) {
			ans = comp(arr);
			ansi = i;
		}
	}
	cout << ansi+1;
}

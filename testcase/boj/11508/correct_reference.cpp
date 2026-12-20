#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int arr[n], sum = 0;
	for(int i=0; i<n; i++)
		cin >> arr[i];
	sort(arr, arr+n, greater<int>());
	for(int i=0; i<n; i++) {
		if(i%3 != 2)
			sum += arr[i];
	}
	cout << sum;
}

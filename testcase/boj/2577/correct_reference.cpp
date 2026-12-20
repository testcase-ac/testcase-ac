#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int i=0; i<(n); i++)
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
	//ios_base::sync_with_stdio(false); cin.tie(NULL);
	int a, b, c;
	cin >> a >> b >> c;
	vector<int> arr(10);
	int num = a*b*c;
	while(num) {
		arr[num%10]++;
		num /= 10;
	}
	rep(i, 10) cout << arr[i] << '\n';
}

#include <iostream>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n, temp;
	cin >> n;
	vector<int> arr(10001);
	rep(i, n) {
		cin >> temp;
		arr[temp]++;
	}
	rep(i, 10001) {
		while(arr[i]) {
			cout << i << '\n';
			arr[i]--;
		}
	}
}

#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	vector<int> freq(7);
	int maxfreq=0, maxfreqi, maxnum=0;
	rep(i, 3) {
		int inp;
		cin >> inp;
		freq[inp]++;
		if(freq[inp] > maxfreq) {
			maxfreq = freq[inp];
			maxfreqi = inp;
		}
		if(maxnum < inp) {
			maxnum = inp;
		}
	}
	if(maxfreq == 3) {
		cout << (10000 + 1000 * maxfreqi);
	} else if (maxfreq == 2) {
		cout << (1000 + 100 * maxfreqi);
	} else cout << (maxnum * 100);

}

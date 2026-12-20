#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>
#include <stack>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
inline int lsb(int i) { return i & (-i);}

int n, k;
void update(int bit[], int i, int val) {
	while(i <= n) {
		bit[i] += val;
		i += lsb(i);
	}
}
int query(int bit[], int i) {
	int ret = 0;
	while(i) {
		ret += bit[i];
		i -= lsb(i);
	}
	return ret;
}

#define MAXN 100000
int bitzero[MAXN+1], bitsign[MAXN+1], arr[MAXN+1];

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	while((cin >> n >> k).good()) {
		for(int i=1; i<=n; i++) {
			int inp;
			cin >> inp;
			arr[i] = inp;
			if(!inp) update(bitzero, i, 1);
			else if(inp < 0) update(bitsign, i, 1);
		}
		while(k--) {
			char c;
			cin >> c;
			if(c == 'C') {
				int i, v;
				cin >> i >> v;
				if(arr[i] >= 0 && v < 0) update(bitsign, i, 1);
				else if(arr[i] < 0 && v >= 0) update(bitsign, i, -1);
				if(arr[i] && !v) update(bitzero, i, 1);
				else if(!arr[i] && v) update(bitzero, i, -1);
				arr[i] = v;
			} else {
				int i, j;
				cin >> i >> j;
				if(query(bitzero, j) - query(bitzero, i-1))
					cout << '0';
				else if((query(bitsign, j)-query(bitsign, i-1)) % 2)
					cout << '-';
				else
					cout << '+';
			}
		}
		cout << '\n';
		set0(bitzero);
		set0(bitsign);
	}
}

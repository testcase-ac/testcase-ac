#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

#define MAXN 4000000
using namespace std;

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	vector<bool> isprime(MAXN+1, true);
	int n;
	cin >> n;
	isprime[0] = isprime[1] = false;
	for(int i=2; i*i<=n; i++) {
		if(isprime[i]) {
			for(int j=i*2;j<=n;j+=i)
				isprime[j] = false;
		}
	}
	int left = 2, right = 2, sum = 2, ans = 0;
	while(right <= n) {
		//printf("left=%d,right=%d,sum=%d\n", left, right, sum);
		if(sum <= n) {
			if(sum == n) ans++;
			right++;
			while(right <= n && !isprime[right]) right++;
			sum += right;
		} else {
			sum -= left;
			left++;
			while(!isprime[left]) left++;
		}
	}
	cout << ans;
}

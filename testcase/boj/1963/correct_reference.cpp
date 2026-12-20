#include <iostream>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <algorithm>
#include <vector>
#include <queue>

#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
#define set0(arr) memset(arr, 0, sizeof(arr))

using namespace std;
int dx[] = {1, -1, 10, -10, 100, -100, 1000, -1000};
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	vector<bool> isprime(10001, true);
	int p=2;
	while(p * p <= 10000) {
		for(int i=p*2; i<=10000; i+=p)
			isprime[i] = false;
		p++;
		while(!isprime[p])
			p++;
	}
	int T;
	cin >> T;
	while(T--) {
		int start, end;
		cin >> start >> end;
		queue<int> que;
		que.push(start);
		int ans = 0;
		bool found = false;
		vector<bool> pushed(10001);
		pushed[start] = true;
		while(!que.empty()) {
			int s = sz(que);
			while(s--) {
				int num = que.front();
				if(num == end) {
					found = true;
					goto out;
				}
				que.pop();
				int addi = 1;
				while(addi <= 1000) {
					int tnum = (num - num % (addi*10) + num % addi);
					rep(i, 10) {
						int ttnum = tnum+i*addi;
						if(addi == 1000 && i == 0) continue;
						if(!isprime[ttnum] || pushed[ttnum]) continue;
						pushed[ttnum] = true;
						que.push(ttnum);
					}
					addi *= 10;
				}
			}
			ans++;
		}
		out:;
		if(found)
			cout << ans << '\n';
	}
}

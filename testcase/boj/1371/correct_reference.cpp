#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

int cnt[26];
int main() {
	//ios::sync_with_stdio(false);cin.tie(NULL);
	int c;
	while((c = getchar()) != EOF) {
		if(isalpha(c)) {
			cnt[c-'a']++;
		}
	}
	int mx = *max_element(cnt, cnt+26);
	rep(i,26) {
		if(cnt[i] == mx)
			cout << (char)('a'+i);
	}
}

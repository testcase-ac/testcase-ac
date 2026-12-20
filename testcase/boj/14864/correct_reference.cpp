#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> set_t;
const int MX = 1e5+2;
int cnt[MX], ans[MX];
vector<int> chk[MX];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n, m;
	cin >> n >> m;
	while(m--) {
		int a, b;
		cin >> a >> b;
		cnt[a]++;
		chk[b].push_back(a);
	}
	set_t st;
	for(int i=1; i<=n; i++) {
		st.insert(i);
	}
	for(int i=1; i<=n; i++) {
		auto it = st.find_by_order(cnt[i]);
		if(it == st.end())
			return !(cout << -1);
		ans[i] = *it;
		st.erase(it);
		for(int c: chk[i]) {
			if(ans[c] < ans[i])
				return !(cout << -1);
		}
	}
	for(int i=1; i<=n; i++) {
		cout << ans[i] << ' ';
	}
}

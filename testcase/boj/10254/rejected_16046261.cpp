#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct pt {
	ll x, y;
	pt operator-(pt a) {
		return {x-a.x, y-a.y};
	}
	bool operator<(pt a) {
		return tie(x, y) < tie(a.x, a.y);
	}
};
ll sq(ll t){return t*t;}
ll cross(pt a, pt b) {return a.x*b.y-a.y*b.x;}
ll ccw(pt a, pt b, pt c) {return cross(b-a, c-b);}
ll distsq(pt a, pt b){return sq(a.x-b.x)+sq(a.y-b.y);}
struct convex_hull {
	vector<pt> arr, lo, hi;
	int n, a, b;
	convex_hull(int _n) {
		n = _n;
		a = b = 0;
		arr.resize(n);
		lo.resize(n);
		hi.resize(n);
		for(int i=0; i<n; i++) {
			cin >> arr[i].x >> arr[i].y;
		}
	}
	void calc() {
		sort(arr.begin(), arr.end());
		for(int i=0; i<n; i++) {
			while(a > 1 && ccw(lo[a-1], lo[a-2], arr[i]) >= 0)
				a--;
			while(b > 1 && ccw(hi[b-1], hi[b-2], arr[i]) <= 0)
				b--;
			lo[a++] = hi[b++] = arr[i];
		}
		return;
	}
	void rot_cali(ll& md, pt& mx1, pt& mx2) {
		int i = 0, j = b-1;
		md = 0;
		while(i < a-1 || j > 0) {
			ll d = distsq(lo[i], hi[j]);
			if(d > md) {
				md = d;
				mx1 = lo[i];
				mx2 = hi[j];
			}
			if(j < 1 || cross(lo[i+1]-lo[i], hi[j]-hi[j-1]) > 0)
				i++;
			else
				j--;
		}
	}
};
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int t;
	cin >> t;
	while(t--) {
		int n;
		cin >> n;
		convex_hull ch(n);
		ch.calc();
		ll md;
		pt mx1, mx2;
		ch.rot_cali(md, mx1, mx2);
		printf("%lld %lld %lld %lld\n", mx1.x, mx1.y, mx2.x, mx2.y);
	}
}

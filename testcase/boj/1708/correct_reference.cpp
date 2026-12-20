#include <bits/stdc++.h>
#define MOD 1000000007
#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i,n) for(int i=0; i<(n); i++)
#define pii pair<int,int>
#define deb(v) cout << #v << ':' << v << '\n';

using namespace std;

struct Point {
	int x, y;
	const Point operator+(const Point &other) const {
		Point res;
		res.x = x + other.x;
		res.y = y + other.y;
		return res;
	};
	const Point operator-(const Point &other) const {
		Point res;
		res.x = x - other.x;
		res.y = y - other.y;
		return res;
	};
};
int ori(Point p1, Point p2, Point p3) {
	ll x1 = p2.x - p1.x, y1 = p2.y - p1.y, x2 = p3.x - p2.x, y2 = p3.y - p2.y;
	ll cross = x1*y2-x2*y1;
	if(cross < 0) return -1;
	else if(cross > 0) return 1; // counterclockwise..?
	else return 0;
}
inline ll sq(ll i) {return i*i;}
inline ll distsq(Point &a, Point &b) {
	return sq(a.x-b.x)+sq(a.y-b.y);
}
int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	Point arr[n];
	int pi = 0, px = MOD, py = MOD;
	rep(i,n) {
		cin >> arr[i].x >> arr[i].y;
		if(arr[i].y < py || (arr[i].y == py && arr[i].x < px)) {
			pi = i;
			px = arr[i].x;
			py = arr[i].y;
		}
	}
	swap(arr[0], arr[pi]);
	//printf("pivot: %d %d\n", px, py);
	sort(arr+1, arr+n, [&arr](Point &a, Point &b) {
		ll o = ori(arr[0], a, b);
		if(o) return o > 0;
		else return distsq(arr[0],a) < distsq(arr[0],b);
	});
	//printf("sorted:\n");
	//for(int i=1; i<n; i++) printf("%d %d\n", arr[i].x, arr[i].y);
	vector<Point> stk = {arr[n-1], arr[0], arr[1]};
	for(int i=2; i<n; i++) {
		while(ori(stk[sz(stk)-2], stk[sz(stk)-1], arr[i]) != 1)
			stk.pop_back();
		stk.push_back(arr[i]);
	}
	//printf("final ans: ");
	cout << sz(stk)-1 << '\n';
	//rep(i,sz(stk)-1) cout << arr[i].x << ' ' << arr[i].y << '\n';
}

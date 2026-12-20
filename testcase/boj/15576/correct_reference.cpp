#include <bits/stdc++.h>
using namespace std;
#define sz(v) ((int)(v).size())
#define all(v) (v).begin(),(v).end()
typedef complex<double> base;
//Credit: http://blog.myungwoo.kr/54
void fft(vector <base> &a, bool invert)
{
    int n = sz(a);
    for (int i=1,j=0;i<n;i++){
        int bit = n >> 1;
        for (;j>=bit;bit>>=1) j -= bit;
        j += bit;
        if (i < j) swap(a[i],a[j]);
    }
    for (int len=2;len<=n;len<<=1){
        double ang = 2*M_PI/len*(invert?-1:1);
        base wlen(cos(ang),sin(ang));
        for (int i=0;i<n;i+=len){
            base w(1);
            for (int j=0;j<len/2;j++){
                base u = a[i+j], v = a[i+j+len/2]*w;
                a[i+j] = u+v;
                a[i+j+len/2] = u-v;
                w *= wlen;
            }
        }
    }
    if (invert){
        for (int i=0;i<n;i++) a[i] /= n;
    }
}
 
void multiply(const vector<int> &a,const vector<int> &b,vector<int> &res)
{
    vector <base> fa(all(a)), fb(all(b));
    int n = 1;
    while (n < max(sz(a),sz(b))) n <<= 1;
    n <<= 1;
    fa.resize(n); fb.resize(n);
    fft(fa,false); fft(fb,false);
    for (int i=0;i<n;i++) fa[i] *= fb[i];
    fft(fa,true);
    res.resize(n);
    for (int i=0;i<n;i++) res[i] = int(fa[i].real()+(fa[i].real()>0?0.5:-0.5));
}
int32_t main() {
	ios::sync_with_stdio(0);cin.tie(0);
	vector<int> a, b, res;
	auto f = [](vector<int>& v) {
		string s;
		cin >> s;
		if(s == "0") {
			cout << 0;
			exit(0);
		}
		for(char c: s)
			v.push_back(c-'0');
		reverse(v.begin(), v.end());
	};
	f(a);
	f(b);
	multiply(a, b, res);
	int c = 0;
	vector<int> v;
	for(int i=0; i<res.size(); i++) {
		res[i] += c;
		c = res[i] / 10;
		v.push_back(res[i] % 10);
	}
	while(c) {
		v.push_back(c%10);
		c /= 10;
	}
	reverse(v.begin(), v.end());
	bool has = 0;
	for(int t: v) {
		if(!t && !has) continue;
		has = 1;
		cout << t;
	}
}

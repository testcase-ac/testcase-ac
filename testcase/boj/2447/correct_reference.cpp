#include <iostream>
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;
#define MAXN 2187
char arr[MAXN][MAXN+1];

void p(int size, int r, int c) {
	if(size == 3) {
		rep(i, 3) rep(j, 3) if(!(i==1&&j==1)) arr[r+i][c+j] = '*';
	} else {
		rep(i, 3) {
			rep(j, 3) {
				if(!(i==1&&j==1))
					p(size/3, r+i*size/3, c+j*size/3);
			}
		}
	}
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	if(n == 1) return !(cout << '*');
	p(n, 0, 0);
	rep(i, n) {
		rep(j, n) cout << (arr[i][j] ? '*' : ' ');
		cout << '\n';
	}
}

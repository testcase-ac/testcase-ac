#include <bits/stdc++.h>
using namespace std;
char arr[1000][1000];
int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int n;
	cin >> n;
	int R = 2*n-1, C = n*2+(n-2)*2+1;
	for(int i=0; i<R; i++) {
		for(int j=0; j<C; j++) {
			arr[i][j] = ' ';
		}
	}
	for(int i=0; i<n; i++) {
		arr[0][i] = arr[0][C-1-i] = arr[R-1][i] = arr[R-1][C-1-i] = '*';
		arr[i][i] = arr[i][C-1-i] = arr[i][n-1+i] = arr[i][C-n-i] = '*';
		arr[R-1-i][i] = arr[R-1-i][n-1+i] = arr[R-1-i][C-1-i] = arr[R-1-i][C-n-i] = '*';
	}
	for(int i=0; i<R; i++) {
		for(int j=C-1; j>=0; j--) {
			if(arr[i][j] == ' ')
				arr[i][j] = 0;
			else
				break;
		}
		cout << arr[i] << '\n';
	}
}

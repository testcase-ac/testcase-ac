#include <iostream>
#include <stdio.h>
#include <string.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int (i)=0; (i)<(n); (i)++)
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
	int n;
	cin >> n;
	int height = n / 3, width = n * 2;
	vector<vector<int>> arr(height);
	arr[0].push_back(0);
	for(int i=1; i<height; i++) {  // handling arr[i]
		arr[i].push_back(arr[i-1].front());
		for(int j=1; j<sz(arr[i-1]); j++) { // handling arr[i][j]
			if(arr[i-1][j-1] < arr[i-1][j] - 1) {  // previous one has no right neighbor + this one has no left neighbor
				arr[i].push_back(arr[i-1][j-1]+1);
				arr[i].push_back(arr[i-1][j]);
			}
		}
		arr[i].push_back(arr[i-1].back()+1);
	}
	/*
	for(auto v: arr) {
		for(int i: v) {
			cout << i << ' ';
		}
		cout << '\n';
	}
	*/
	for(int i=0; i<height; i++) {
		int padding = (height - 1 - i) * 3;
		for(int j=0; j<sz(arr[i]); j++) {
			arr[i][j] = arr[i][j] * 6 + padding;
		}
	}
	for(int i=0; i<height; i++) {
		char str[3][width+1];
		memset(str, ' ', sizeof(str));
		str[0][width] = str[1][width] = str[2][width] = '\0';
		for(int t: arr[i]) {
			str[0][t+2] = str[1][t+1] = str[1][t+3] = str[2][t] = str[2][t+1] = str[2][t+2] = str[2][t+3] = str[2][t+4] = '*';
		}
		for(int j=0; j<3; j++){
			printf("%s\n", str[j]);
		}

	}
}

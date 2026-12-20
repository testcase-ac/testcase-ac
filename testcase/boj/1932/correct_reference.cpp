#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
	int N;
	cin >> N;
	int triangle[N][N];
	for(int i=0; i<N; i++) {
		for(int j=0; j<=i; j++) {
			cin >> triangle[i][j];
		}
	}
	int dp[N][N];  // dp[i][j]: maximum achievable if (i,j) element was the top of the triangle. ans=dp[0][0]
	for(int i=0; i<N;i++) {
		dp[N-1][i] = triangle[N-1][i];
	}
	for(int i=N-2;i>=0;i--) {
		for(int j=0; j<=i; j++){
			dp[i][j] = max(dp[i+1][j], dp[i+1][j+1]) + triangle[i][j];
		}
	}
	cout << dp[0][0];
}

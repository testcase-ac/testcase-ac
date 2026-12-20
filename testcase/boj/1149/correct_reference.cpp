#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <vector>
#include <algorithm>
#define another1(j) ((j==0) ? 1 : 0)  // 0->1, 1->0, 2->0
#define another2(j) ((j==2) ? 1 : 2)  // 0->2, 1->2, 2->1

using namespace std;

int main() {
	int N, temp;
	cin >> N;
	int costs[N][3];
	for(int i=0; i<N; i++) {
		for(int j=0; j<3; j++) {
			cin >> temp;
			costs[i][j] = temp;
		}
	}
	int dp[N][3];  // dp[i][j]: the cost of painting house 0 to house i, when house i is painted with color j
	for(int i=0;i<3;i++) dp[0][i] = costs[0][i];
	for(int i=1; i<N; i++) {
		for(int j=0; j<3; j++) {
			dp[i][j] = min(dp[i-1][another1(j)], dp[i-1][another2(j)]) + costs[i][j];
		}
	}
	cout << min(min(dp[N-1][0], dp[N-1][1]), dp[N-1][2]);

}

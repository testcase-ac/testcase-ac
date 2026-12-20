#include <iostream>
#include <string>
#include <vector>
#include <string>
#include <stack>
#include <cmath>
#include <algorithm> 
#include <map>
#include <set>
#include <queue>
#include <memory.h>
#include <unordered_map>
#include <sstream>
#include <deque>

using namespace std;

#define MAX 987654321

int main()
{
	cin.tie(0); cout.tie(0); ios::sync_with_stdio(false);

	int n, k;
	cin >> n >> k;

	vector<vector<int>> dp(n + 2, vector<int>(n + 2));

	dp[1][1] = 1;

	for (int i = 2; i <= n + 1; i++)
	{
		for (int j = 1; j <= i; j++)
		{
			dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
		}
	}
	
	cout << dp[n + 1][k + 1];


	return 0;
}

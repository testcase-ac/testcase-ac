#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> dp;

void calcFibo() {
  dp.push_back(1);
  dp.push_back(1);
  int curIdx = 1;
  while (true) {
    int cur = dp[curIdx - 1] + dp[curIdx];
    if (cur > 1e9) {
      dp.push_back(cur);
      return;
    }
    dp.push_back(cur);
    curIdx++;
  }
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  calcFibo();

  int T;
  cin >> T;
  while (T--) {
    int N;
    cin >> N;
    int remain = N;
    vector<int> answer;
    while (remain > 0) {
      for (int i = 1; i <= (int)dp.size(); i++) {
        if (dp[i] > remain) {
          answer.push_back(dp[i - 1]);
          remain -= dp[i - 1];
          break;
        }
      }
    }
    reverse(answer.begin(), answer.end());
    for (auto& ele : answer) cout << ele << " ";
    cout << '\n';
  }
  return 0;
}

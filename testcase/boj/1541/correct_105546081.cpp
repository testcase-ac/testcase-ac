#include <iostream>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  string s, temp;
  cin >> s;
  int ans = 0;
  bool hasneg = false;
  for (char c : s) {
    if (c == '+' || c == '-') {
      int i = stoi(temp);
      if (i > 0 && hasneg)
        ans -= i;
      else
        ans += i;
      if (temp[0] == '-')
        hasneg = true;
      temp = c;
    } else {
      temp += c;
    }
  }
  int i = stoi(temp);
  ans += (i > 0 && hasneg ? -i : i);
  cout << ans;
}

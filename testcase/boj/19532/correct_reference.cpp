#include <iostream>
#include <numeric>
#include <cmath>
using std::cin;
using std::cout;
using std::abs;
int main(){
  std::ios::sync_with_stdio(false);
  cin.tie(NULL);
  int x1,y1,n1,x2,y2,n2,sumx = 0,sumy = 0;
  cin >> x1 >> y1 >> n1 >> x2 >> y2 >> n2;
  int a = x1 * y2 - y1 * x2;
  sumx = (n1 * y2 - y1 * n2)/a;
  sumy = (x1 * n2 - n1 * x2)/a;
  cout << sumx << ' ' << sumy << "\n";
  return 0;
}

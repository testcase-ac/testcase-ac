#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#define rep(i,n) for(int i=0; i<n; i++)
using namespace std;


int main() {
    int csum = 0, ans = 0;
    rep(i,10) {
        int t;
        cin >> t;
        csum += t;
        if(abs(csum-100) <= abs(ans - 100)) ans = csum;
    }
    cout << ans;
    
}

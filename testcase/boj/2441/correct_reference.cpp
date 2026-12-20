#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int i=0; i<(n); i++)
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
    int n;
    cin >> n;
    for(int st=n; st>=1; st--) {
        rep(i, n-st) cout << ' ';
        rep(i, st) cout << '*';
        cout << '\n';
    }
}

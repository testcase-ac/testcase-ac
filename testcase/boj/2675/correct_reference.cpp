#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define rep(i, n) for(int i=0; i<(n); i++)
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
    //ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t, l;
    string str;
    cin >> t;
    while(t--) {
        cin >> l >> str;
        for(char c: str) {
            rep(i, l)
                cout << c;
        }
        cout << '\n';
    }
}

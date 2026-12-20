#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
    int n;
    cin >> n;
    for(int s=n; s>=1; s--){
        for(int i=0; i<s; i++) {
            cout << '*';
        }
        cout << '\n';
    }
}

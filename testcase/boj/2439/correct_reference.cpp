#include <iostream>
#include <stdio.h>
#include <vector>

#define ll long long
#define sz(x) ((int)((x).size()))

using namespace std;

int main() {
    int n;
    cin >> n;
    for(int star=1; star<=n; star++) {
        for(int i=0; i<(n-star); i++)
            cout << ' ';
        for(int i=0; i<star; i++)
            cout << '*';
        cout << '\n';
    }
}

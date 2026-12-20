#include <bits/stdc++.h>
#define sz(x) ((int)((x).size()))
using namespace std;

bool firstwin[1001];

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	firstwin[0] = true;
	firstwin[1] = false;
	firstwin[2] = true;
	firstwin[3] = false;
	for(int i=4; i<=1000; i++) {
        if(!firstwin[i-1] || !firstwin[i-3] || !firstwin[i-4]) {
            firstwin[i] = true;
        } else
            firstwin[i] = false;
	}
	int n;
	cin >> n;
    cout << (firstwin[n] ? "SK" : "CY");
}

#include <bits/stdc++.h>
using namespace std;

bool ptn[5] = {1,0,1,1,0};
int main() {
	long long n;
	cin >> n;
	cout << (ptn[(n-1)%5] ? "SK" : "CY");
}

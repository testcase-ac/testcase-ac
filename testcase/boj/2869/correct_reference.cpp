#include <iostream>

using namespace std;

int main() {
	int a, b, v;
	cin >> a >> b >> v;
	v -= a;
	if(v <= 0) 
		cout << 1;
	else {
		cout << (v%(a-b) == 0 ? v/(a-b) : v/(a-b)+1) + 1;
	}
}

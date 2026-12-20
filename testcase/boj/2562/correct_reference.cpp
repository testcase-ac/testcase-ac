#include <iostream>

using namespace std;

int main() {
	int m=-1, mi, temp;
	for(int i=1; i<=9; i++) {
		cin >> temp;
		if(temp > m) {
			m = temp;
			mi = i;
		}
	}
	cout << m << '\n' << mi;
}

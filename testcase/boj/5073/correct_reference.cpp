#include<iostream>

using namespace std;

int main()
{
	int a, b, c;
	cin >> a >> b >> c;

	while (a && b&& c) {
		int maxNum = max(max(a, b), c);

		if (a == b && b == c && a == c) {
			cout << "Equilateral" << '\n';
		}
		else if ( a + b <= maxNum || b +c <=maxNum || a +c <= maxNum) {
			cout << "Invalid" << '\n';
		}
		else if (a == b || a == c || b == c) {
			cout << "Isosceles" << '\n';
		}
		else if (a != b && b != c && a != c) {
			cout << "Scalene " << '\n';
		}

		
		cin >> a >> b >> c;

	}



}

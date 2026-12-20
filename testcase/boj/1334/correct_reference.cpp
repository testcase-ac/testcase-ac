#include <iostream>
#include <deque>
#include <string>
#include <vector>

using namespace std;

void correction(deque<int>& data) { //The troublemaker

	for (int i = data.size() - 1; i >= 0; i--) {
		if (i != 0) {
			if (data[i] >= 10) {
				data[i - 1] += data[i] / 10;
				data[i] %= 10;
			}
			else continue;
		}
		else {
			if (data[i] >= 10) {
				data.push_front(data[i] / 10);
				data[i] %= 10;
			}
		}
	}
	
}

vector<int> palin_numero(const deque<int>& half, const int& size) { //makeshift solution
	vector<int> val(size, 0);
	if (size % 2 == 0) {
		for (int i = 0; i < size / 2; i++) {
			val[i] = half[i] % 10, val[size - 1 - i] = half[i] % 10;
		}
	}
	else if (size % 2 == 1) {
		for (int i = 0; i < size / 2; i++) {
			val[i] = half[i] % 10, val[size - 1 - i] = half[i] % 10;
		}
		val[size / 2] = half[size / 2] % 10;
	}
	return val;
}

int main() {

	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	string x;
	cin >> x;

	vector<int> x_int;
	for (int i = 0; i < x.length(); i++) {
		x_int.push_back(x[i] - '0');
	}

	deque<int> x_halved;

	if (x_int.size() == 1) {
		if (x_int.front() != 9) {
			cout << x_int.front() + 1 << '\n';
			return 0;
		}
		else {
			cout << 11 << '\n';
			return 0;
		}
	}
	else if (x_int.size() % 2 == 0) {

		for (int i = 0; i < x_int.size() / 2; i++) {
			x_halved.push_back(x_int[i]);
		}

	}
	else if (x_int.size() % 2 == 1) {
		for (int i = 0; i < x_int.size() / 2 + 1; i++) {
			x_halved.push_back(x_int[i]);
		}
	}

	deque<int> x_plus_one = x_halved;
	x_plus_one.back()++;
	correction(x_plus_one);

	vector<int> ans1, ans2;
	if (x_halved.size() == x_plus_one.size()) {
		ans1 = palin_numero(x_halved, x_int.size());
		ans2 = palin_numero(x_plus_one, x_int.size());
	}
	else {
		if (x_int.size() % 2 == 1) {
			x_plus_one.pop_back();
			ans1 = palin_numero(x_halved, x_int.size());
			ans2 = palin_numero(x_plus_one, x_int.size() + 1);
		}
		else if (x_int.size() % 2 == 0) {
			ans1 = palin_numero(x_halved, x_int.size());
			ans2 = palin_numero(x_plus_one, x_int.size() + 1);
		}
	}

	if (x_int < ans1) {
		for (int& x : ans1) {
			cout << x;
		}
	}
	else {
		for (int& x : ans2) {
			cout << x;
		}
	}
	cout << '\n';
	return 0;

}

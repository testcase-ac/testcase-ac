#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>


using namespace std;

int main() {
	int N, M;
	cin >> N >> M;

	vector<int> prime;
	if(M >= 2) prime.push_back(2);
	double sqrtOfi;
	for(int i=3; i<=M; i+=2) {
		bool divisible = false;
		sqrtOfi = sqrt(i);
		for(int p: prime) {
			if(p > sqrtOfi) break;
			if(i % p == 0) {
				divisible = true; 
				break;
			}
		}
		if(!divisible)
			prime.push_back(i);
	}
	auto lo = lower_bound(prime.begin(), prime.end(), N);
	/*
	The problem was: when M was less then max(pre_defined_prime),
	lo would locate to first element since lower_bound finds first value GE M.
	Either use pre_defined_prime and use upper_bound(lo, prime.end(), M) instead of prime.end() or not use pre_defined_prime.
	*/
	if(lo == prime.end()) {
		cout << -1;
	} else {
		cout << accumulate(lo, prime.end(), 0) << endl;
		cout << *lo << endl;
	}
}

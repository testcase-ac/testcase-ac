#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <vector>
// 체
using namespace std;

char *isPrime;
void calcIsPrimeTo(int size) {
	isPrime = (char *)malloc(size + 1);
	memset(isPrime, 1, sizeof(char) * (size + 1));
	isPrime[0] = 0;
	isPrime[1] = 0;
	int p=2;
	while(p * p <= size) {
		for(int i=p*2; i<=size; i+=p)
			isPrime[i] = 0;
		p++;
		while(!isPrime[p])
			p++;
	}
} 


int main() {
	vector<int> nArr;
	int N, NMax=0;
	cin >> N;
	while(N) {
		nArr.push_back(N);
		if(N > NMax)
			NMax = N;
		cin >> N;
	}
	const int SIZE = NMax*2+1;
	calcIsPrimeTo(SIZE);
	for(int n: nArr) {
		int cnt = 0;
		for(int i=n+1;i<=2*n;i++) {
			if(isPrime[i])
				cnt++;
		}
		cout << cnt << endl;
	}
}

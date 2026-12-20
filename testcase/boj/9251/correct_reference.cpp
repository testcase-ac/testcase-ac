#include <iostream>
#include <stdio.h>
#include <string.h>
#include <vector>

#define ll long long
#define sz(x) ((int)(x).size())
#define rep(i, n) for(int i=0; i<(n); i++)
using namespace std;

int main() {
	string s1, s2;
	cin >> s1 >> s2;
	int partialLCS[sz(s1)+1][sz(s2)+1];  // [0, i) bound
	memset(partialLCS, 0, sizeof(partialLCS));
	for(int i=1; i<=sz(s1); i++) {
		for(int j=1; j<=sz(s2); j++) {
			if(s1[i-1] == s2[j-1]) {
				partialLCS[i][j] = partialLCS[i-1][j-1] + 1;
			} else {
				partialLCS[i][j] = max(partialLCS[i][j-1], partialLCS[i-1][j]);
			}
		}
	}
	cout << partialLCS[sz(s1)][sz(s2)];

}

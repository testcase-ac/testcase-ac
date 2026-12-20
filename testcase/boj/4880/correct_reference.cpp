#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(0);cin.tie(0);
	int a[3];
	while(1) {
		for(int i=0; i<3; i++) {
			cin >> a[i];
		}
		if(!a[0] && !a[1] && !a[2]) break;
		if(a[1] - a[0] == a[2] - a[1])
			printf("AP %d\n", a[2] + a[1] - a[0]);
		else if(a[1] / a[0] == a[2] / a[1])
			printf("GP %d\n", a[2] * a[1] / a[0]);
	}
}

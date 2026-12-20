#include <iostream>
#define rep(i, n) for(int i=0; i<(n); i++)

using namespace std;
#define MAXN 100000
int inordermap[MAXN+1], postorder[MAXN];

void printpre(int inl, int inr, int postl, int postr) {
	if(inl >= inr && postl >= postr)
		return;
	int root = postorder[postr-1];
	cout << root << ' ';
	int i = inordermap[root];
	printpre(inl, i, postl, postl + i - inl);
	printpre(i+1, inr, postl + i - inl, postr - 1);
}

int main() {
	ios::sync_with_stdio(false);cin.tie(NULL);
	int n;
	cin >> n;
	rep(i,n) {
		int temp;
		cin >> temp;
		inordermap[temp] = i;
	}
	rep(i,n) cin >> postorder[i];
	printpre(0, n, 0, n);
}

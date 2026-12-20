#include <iostream>
#include <string.h>

using namespace std;

int N, M;
int arr[10][10];
int diseaseCheck[10][10];
bool visited[10][10];
int cnt;
int dx[4] = {0, 0, -1, 1};
int dy[4] = {-1, 1, 0, 0};
int maxx = -1000;

int sizeOfSafetyArea() {
	int result = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (diseaseCheck[i][j] == 0) {  // bug 2
				result++;
			}
		}
	}
	return result;
}

bool isInside(int i, int j) {
	if (0 <= i && i < N && 0 <= j && j < M)
		return true;
	else return false;

}

void disease(int i, int j) {
	for (int k = 0; k < 4; k++) {
		if (isInside(i+dx[k], j+dy[k]) && diseaseCheck[i+dx[k]][j+dy[k]] == 0) {
			diseaseCheck[i+dx[k]][j+dy[k]] = 2;
			disease(i+dx[k], j+dy[k]);
		}
	}
	// cout << "after disease" << endl;
	// for (int i = 0; i < N; i++) {
	// 	for (int j = 0; j < M; j++) {
	// 		cout << diseaseCheck[i][j] << ' ';
	// 	}
	// 	cout << endl;
	// }
}

void safetyArea(int i, int j) {
	if (j == M) {
		i++; j = 0;
	}
	if (i == N && j == 0) {
		return;
	}

	if (arr[i][j] == 0) {
		cnt++; visited[i][j] = true;
		// cout << "wall is placed in " << i << " " << j << endl;
		// cout << "cnt: " << cnt << endl;
		arr[i][j] = 1;

		if (cnt == 3) {
			memcpy(diseaseCheck, arr, sizeof arr); // bug 1
			for(int a=0; a<N; a++) {
				for(int b=0; b<M; b++) {
					if(arr[a][b] == 2)
						disease(a, b); // bug 3
				}
			}
			int ret = sizeOfSafetyArea();
			if (ret > maxx) {
				maxx = ret;
			}
			cnt--;
			visited[i][j] = false;
			arr[i][j] = 0;
			safetyArea(i, j + 1); // bug 4
			return;
		}
		safetyArea(i, j + 1);
		cnt--;
		visited[i][j] = false;
		arr[i][j] = 0;
	}	
	safetyArea(i, j + 1);
}


int main() {
	cin >> N >> M;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			cin >> arr[i][j];
		}
	}

	safetyArea(0, 0);

	cout << maxx << endl;
}

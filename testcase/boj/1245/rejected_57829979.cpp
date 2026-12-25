#include <bits/stdc++.h>
using namespace std;
#define int long long
int arr[100][100], seen[100][100], n, m;
int dfs(int i, int j, int target) {
    if (i < 0 || i >= n || j < 0 || j >= m) {
        return 0;
    }
    if (seen[i][j]) {
        return 0;
    }
    if (arr[i][j] != target) {
        return arr[i][j];
    }
    seen[i][j] = 1;
    int mx_h = 0;
    for(int x=-1; x<=1; x++){
        for(int y=-1; y<=1; y++){
            mx_h = max(mx_h, dfs(i+x, j+y, target));
        }
    }
    return mx_h;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> arr[i][j];
        }
    }
    int ans = 0;
    for(int h=1; h<500; h++){
        memset(seen, 0, sizeof(seen));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (arr[i][j] == h && !seen[i][j]) {
                    int d = dfs(i, j, h);
                    if (d <= h) {
                        ans++;
                    }
                }
            }
        }
    }
    cout << ans;
}
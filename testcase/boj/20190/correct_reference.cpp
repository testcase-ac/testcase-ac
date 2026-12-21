#include <bits/stdc++.h>
using namespace std;
#define int long long

const int H = 20, MX = 1 << H;
int t[MX * 2], d[MX], diff[MX], arr[MX], total;
void apply(int i, int v) {
    t[i] += v;
    if(i < MX) d[i] += v;
}
void build(int i) {
    while(i > 1) {
        i /= 2;
        t[i] = min(t[i * 2], t[i * 2 + 1]) + d[i];
    }
}
void push(int i) {
    for(int h = H; h > 0; h--) {
        int p = i >> h;
        if(d[p]) {
            apply(p * 2, d[p]);
            apply(p * 2 + 1, d[p]);
            d[p] = 0;
        }
    }
}
// range increment
void update(int l, int r, int u) {
    l += MX, r += MX;
    int l0 = l, r0 = r;
    while(l < r) {
        if(l & 1) apply(l++, u);
        if(r & 1) apply(--r, u);
        l /= 2, r /= 2;
    }
    build(l0);
    build(r0 - 1);
}

// min query
int query(int l, int r) {
    l += MX, r += MX;
    int res = 1e18;
    push(l);
    push(r - 1);
    while(l < r) {
        if(l & 1) res = min(res, t[l++]);
        if(r & 1) res = min(res, t[--r]);
        l /= 2, r /= 2;
    }

    return res;
}

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
        update(arr[i] + 1, MX, 1);
    }
    for(int i = 0; i < N; i++) {
        update(arr[i] + 1, MX, -1);
        int mn = query(0, MX);
        int val = query(arr[i], arr[i] + 1);

        total += val;
        diff[i] = val - mn;
        update(0, arr[i], 1);
    }
    total /= 2;
    for(int i = 0; i < N; i++) {
        cout << total - diff[i] << ' ';
    }
}

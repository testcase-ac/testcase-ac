#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    string ans;
    string s;
    while(getline(cin, s)) {
        string cur;
        for(char c: s) {
            if(isalpha(c) || c == '-') {
                cur += c;
            } else {
                if(cur == "E-N-D") {
                    goto final;
                }
                if(cur.size() > ans.size()) {
                    ans = cur;
                }
                cur.clear();
            }
        }
        if(cur == "E-N-D") {
            goto final;
        }
        if(cur.size() > ans.size()) {
            ans = cur;
        }
        cur.clear();
    }
    final:;
    for(char t: ans) {
        if(isalpha(t)) {
            cout << (char)tolower(t);
        } else {
            cout << t;
        }
    }
}

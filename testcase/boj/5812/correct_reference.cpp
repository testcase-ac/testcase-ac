#include <bits/stdc++.h>
using namespace std;
const int MX = 1e6 + 2, H = 20;
struct node {
    int sparse[H], len;
    char c;
};
int ptr[MX], cur = 1;
vector<node> nodes;
void type_letter(char c) {
    node nd = {{ptr[cur - 1]}, nodes[ptr[cur - 1]].len + 1, c};
    for(int s = 1; s < H; s++) {
        nd.sparse[s] = nodes[nd.sparse[s - 1]].sparse[s - 1];
    }
    nodes.push_back(nd);
    ptr[cur] = nodes.size() - 1;
    cur++;
}
void undo_commands(int u) {
    ptr[cur] = ptr[cur - 1 - u];
    cur++;
}
char get_letter(int u) {
    int p = ptr[cur - 1];
    int up = nodes[p].len - u - 1;
    for(int s = H - 1; s >= 0; s--) {
        if((1 << s) <= up) {
            p = nodes[p].sparse[s];
            up -= (1 << s);
        }
    }
    return nodes[p].c;
}
int32_t main() {
    cin.tie(0)->sync_with_stdio(0);
    int N;
    cin >> N;
    int i = 1;

    nodes.push_back({{0}, 0, ' '});
    while(N--) {
        string s;
        cin >> s;
        if(s[0] == 'T') {
            string cs;
            cin >> cs;
            char c = cs[0];
            type_letter(c);
        } else if(s[0] == 'U') {
            int u;
            cin >> u;
            undo_commands(u);
        } else if(s[0] == 'P') {
            int t;
            cin >> t;
            cout << get_letter(t) << '\n';
        }
    }
}

#include <bits/stdc++.h>

using namespace std;
inline int k(int i){return i*i*i;}
map<int,int> cubert;
vector<tuple<int,int,int>> v[101];
int main(){
    for(int i=1; i<=100; i++)
        cubert[k(i)] = i;
    for(int a=2; a<=100; a++)
        for(int b=a; b<=100; b++)
            for(int c=b; c<=100; c++) {
                int t = k(a)+k(b)+k(c);
                if(cubert.count(t))
                    v[cubert[t]].push_back({a,b,c});
            }
    for(int i=1; i<=100; i++)
        for(auto& t: v[i]) {
            int a,b,c;
            tie(a,b,c) = t;
            printf("Cube = %d, Triple = (%d,%d,%d)\n", i, a, b, c);
        }
}

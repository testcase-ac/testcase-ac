#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    cout.tie(NULL);
    int n;
    cin >> n;
    vector <pair<int,int>> v;
    int end,start;
    for (int i = 0; i<n; i++){
        cin >> start >> end;
        v.push_back({end,start});
    }
    sort(v.begin(),v.end());
    int time = v[0].first;
    int sum = 1;
    for (int i=1; i<n; i++){
        if(v[i].second >= time){
            sum++;
            time = v[i].first;
        }
    }
    cout << sum;
    return 0;
}

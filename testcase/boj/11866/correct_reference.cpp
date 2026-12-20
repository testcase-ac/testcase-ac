#include <iostream>
using namespace std;
#include <vector>
int main(){
    
    int n,k;
    cin>>n>>k;
    
    
    vector<int> v(n);
    
    for(int i=0; i<n; i++){
        v[i]=i+1;
    }
    
    
    int cnt=0;
    vector<int> r;
    
    while (!v.empty()){
        cnt=(cnt+k-1)%v.size();
        r.push_back(v[cnt]);
        v.erase(v.begin()+cnt);
    }
    
    cout<<"<";
    for(size_t i=0; i<r.size(); i++){
        cout<<r[i]<<(i<r.size()-1 ? ", ":"");
    }cout<<">";
    
}

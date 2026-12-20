#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin>>t;
    
    int x1, y1, r1, x2, y2, r2;
    for(int i=0;i<t;i++)
    {
        cin>>x1>>y1>>r1>>x2>>y2>>r2;
        
        unsigned int d=pow(x1-x2, 2)+pow(y1-y2, 2);
        unsigned int a=pow(r1-r2, 2);
        unsigned int b=pow(r1+r2, 2);
        if(d==0)
        {
            if(r1==r2) cout<<"-1\n";
            else cout<<"0\n";
        }
        else if(a<d && d<b) cout<<"2\n";
        else if(a==d || b==d) cout<<"1\n";
        else cout<<"0\n";
    }
    
    return 0;
}

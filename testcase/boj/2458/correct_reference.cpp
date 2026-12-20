#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

int n, m;
vector<int> upper[501];
vector<int> lower[501];

bool visited[501];
int k;

void travel_upper(int x) //short->tall
{
    for(int i=0;i<upper[x].size();i++)
    {
        int idx=upper[x][i];
        if(!visited[idx])
        {
            visited[idx]=1;
            k++;
            travel_upper(idx);
        }
    }
}

void travel_lower(int x) //tall->short
{
    for(int i=0;i<lower[x].size();i++)
    {
        int idx=lower[x][i];
        if(!visited[idx])
        {
            visited[idx]=1;
            k++;
            travel_lower(idx);
        }
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    cin>>n>>m;
    
    for(int i=0;i<m;i++)
    {
        int a, b;
        cin>>a>>b;
        upper[a].push_back(b);
        lower[b].push_back(a);
    }
    
    int ans=0;
    int x, y;
    for(int i=1;i<=n;i++)
    {
        memset(visited, 0, sizeof(visited));
        visited[i]=1;
        k=1;
        travel_upper(i);
        x=k;
        
        memset(visited, 0, sizeof(visited));
        visited[i]=1;
        k=1;
        travel_lower(i);
        y=k;
        
        if(x+y-1==n) ans++; //자기 자신은 두번 셈 -> -1 해주기
    }
    
    cout<<ans;

    return 0;
}

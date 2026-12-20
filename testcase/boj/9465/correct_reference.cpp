#include <iostream>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int t;
    cin>>t;
    
    int n;
    while(t--)
    {
        cin>>n;
        
        int map[2][100000];
        for(int i=0;i<2;i++)
        {
            for(int j=0;j<n;j++) cin>>map[i][j];
        }
        
        if(n==1)
        {
            cout<<max(map[0][0], map[1][0])<<"\n";
            continue;
        }
        
        /*점화식
        대각선 or 한칸 뛰고 대각선
        dp[0][i]=map[0][i]+max(dp[1][i-1], dp[1][i-2]);
        dp[1][i]=map[1][i]+max(dp[0][i-1], dp[0][i-2]);
        */
        
        int dp[2][100000];
        dp[0][0]=map[0][0];
        dp[1][0]=map[1][0];
        dp[0][1]=map[0][1]+dp[1][0];
        dp[1][1]=map[1][1]+dp[0][0];
        for(int i=2;i<n;i++)
        {
            dp[0][i]=map[0][i]+max(dp[1][i-1], dp[1][i-2]);
            dp[1][i]=map[1][i]+max(dp[0][i-1], dp[0][i-2]);
        }
        
        cout<<max(dp[0][n-1], dp[1][n-1])<<"\n";
    }
    
    return 0;
}

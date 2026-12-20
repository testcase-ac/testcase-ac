#include <iostream>
#include <string>

using namespace std;
#define int long long
#define ld long double

signed main()
{
    string s="WelcomeToSMUPC";
    int n;
    cin >> n;
    cout << s[(n-1)%14];
}

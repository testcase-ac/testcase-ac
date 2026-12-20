#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int N;
    cin >> N;
    
    vector<int> sizes(N);
    for (int i = 0; i < N; i++) {
        cin >> sizes[i];
    }
    
    sort(sizes.begin(), sizes.end());
    
    long long count = 0;
    for (int i = 0, j = 0; i < N; i++) {
        while (j < i) {
            if (sizes[j] * 10 >= sizes[i] * 9) {
                break;
            }
            j++;
        }
        
        count += max(0, i - j);
    }
    
    cout << count << endl;
    
    return 0;
}

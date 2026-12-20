#include <cstdio>
#include <algorithm>

using namespace std;


#define BUFFER 1 << 17
char rb[BUFFER];
int len, r;

char read()
{
    if (r == len)
    {
        len = fread(rb, 1, BUFFER, stdin);
        r = 0;
    }
    return rb[r++];
}

int readInt()
{
    int num = 0;
    char temp = read();

    while (temp >= '0' && temp <= '9')
    {
        num = num * 10 + temp - 48;
        temp = read();
    }

    return num;
}

int arr[200001];
int cnt[11];

bool isOver()
{
    int count = 0;
    for (int i = 1; i <= 10; i++)
    {
        if (cnt[i])
            count++;
    }

    return count > 2;
}

int main()
{
    int n = readInt();
    for (int i = 0; i < n; i++)
    {
        arr[i] = readInt();
    }

    int left = 0;
    int right = 0;
    int max = -1;

    while (left < n)
    {
        while (right < n)
        {
            cnt[arr[right++]]++;
            if (isOver())
            {
                cnt[arr[--right]]--;
                break;
            }
        }

        max = std::max(max, right - left);
        cnt[arr[left++]]--;
    }

    printf("%d", max);
}

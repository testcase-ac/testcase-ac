#include<stdio.h>

int main() {
    int T, n[30] = { 0, }, m, n1, n2,a,b;
    char str[100001];
    scanf("%d", &T);
    for (int i = 0; i < T; i++) {
        scanf("%s", &str);
        m = 0;
        n1 = 0;
        n2 = 0;
        a = 0;
        b = 0;
        while (str[m] != '\0') {
            m++;
        }for (int j = 0; j < m / 2; j++) {
            if (str[j + n1] != str[m - 1 - j]) {
                n1++;
                if (a == 1) continue;
                if (str[j + n1] != str[m - 1 - j]) {
                    n1++;
                    a = 1;
                }
            }
        }for (int j = 0; j < m / 2; j++){
            if (str[j] != str[m - 1 - j - n2]) {
                n2++;
                if (b == 1) continue;
                if (str[j] != str[m - 1 - j - n2]) {
                    n2++;
                    b = 1;
                }
            }
        }if (n1 == 0 && n2 == 0) n[i] = 0;
        else if (n1 == 1 || n2 == 1) n[i] = 1;
        else n[i] = 2;
    }
    for (int i = 0; i < T; i++) {
        printf("%d\n", n[i]);
    }

    return 0;
}

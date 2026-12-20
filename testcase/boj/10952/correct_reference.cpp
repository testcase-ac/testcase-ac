#include <stdio.h>

int main() {
    int n, a, b;
    while(scanf("%d%d", &a, &b) != EOF) {
        if(a == 0 && b == 0) return 0;
        printf("%d\n", a+b);
    }
}

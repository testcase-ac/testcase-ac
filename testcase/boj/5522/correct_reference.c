#include <stdio.h>

int main() {
    int s=0, t;
    for(int i=0; i<5; i++) {
        scanf("%d", &t);
        s += t;
    }
    printf("%d", s);
}

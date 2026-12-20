#include <stdio.h>
#include <stdlib.h>
int main()
{
    int A, B, C;
    scanf("%d\n%d\n%d",&A,&B,&C);
    int result_num = A + B - C;
    char str_A[12], str_B[12], str_C[12];
    sprintf(str_A, "%d", A);
    sprintf(str_B, "%d", B);
    sprintf(str_C, "%d", C);
    char result_str[25];
    sprintf(result_str, "%s%s", str_A, str_B);
    int result_str_num = atoi(result_str) - C;
    printf("%d\n", result_num);
    printf("%d\n", result_str_num);
    return 0;
}

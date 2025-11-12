#include <stdio.h>
//memorizare
int f(int n)
{
    if(n<=2) return 1;
    else return f(n-1) + f(n-2) + f(n-3);
}

int main()
{
    int n;
    scanf("%d",&n);
    printf("%d\n", f(n));
    return 0;
}
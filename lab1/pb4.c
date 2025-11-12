#include <stdio.h>

int cifre(int n)
{
    if(n<10) return n;
    else return n%10 + cifre(n/10);
}

int main()
{
    int n;
    scanf("%d",&n);
    printf("%d",cifre(n));
    return 0;
}
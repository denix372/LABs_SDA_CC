#include <stdio.h>

int putere(int a, int n)
{
    if(n==0) return 1;
    else return a*putere(a,n-1);
}

int main()
{
    int a,n;
    scanf("%d%d",&a,&n);
    printf("%d",putere(a,n));
    return 0;
}
#include <stdio.h>
#include <string.h>

int fact(int n)
{
    if(n==0) return 1;
    else return n*fact(n-1);
}

int main()
{
    int n,v;
    scanf("%d",&n);
    v=fact(n);
    printf("%d\n",v);
    return 0;
}
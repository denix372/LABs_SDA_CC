#include <stdio.h>

int prim(int n, int div)
{
    if(div*div>n) return 1;
    if(n%div==0) return 0;
    return prim(n, div+1);
}

int main()
{
    int n;
    scanf("%d",&n);
    if( prim(n,2) )
        printf("Nr este prim\n");
    else printf("Nr nu este prim\n");
}
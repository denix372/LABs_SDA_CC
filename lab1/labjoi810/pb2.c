#include <stdio.h>

int elimcif(int n, int c)
{
    if(n==0) return 0;
    else if(n%10==c) return elimcif(n/10,c);
    else return elimcif(n/10,c)*10 + n%10;
}

int main()
{
    int n,c;
    scanf("%d%d",&n,&c);
    printf("%d\n",elimcif(n,c));
    return 0;
}
#include <stdio.h>

int conv(int n,int b)
{
    if(n<=1) return n;
    else return conv(n/b,b)*10+n%b;
}
int main()
{
    int n,b;
    scanf("%d%d",&n,&b);
    printf("%d",conv(n,b));
    return 0;
}
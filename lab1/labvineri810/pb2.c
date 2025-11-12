#include <stdio.h>

int cmmdc(int a, int b)
{
    if(b==0) return a;
    return cmmdc(b, a%b);
}

int main()
{
    int a,b;
    scanf("%d%d",&a,&b);
    printf("%d\n",cmmdc(a,b));
    return 0;
}
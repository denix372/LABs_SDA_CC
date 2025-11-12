#include <stdio.h>
/*
int cmmdc(int a, int b)
{
    if(a==b) return a;
    else if(a>b) return cmmdc(a-b,b);
    else return cmmdc(a,b-a);
}*/

int cmmdc(int a, int b)
{
    if(b==0) return a;
    else return cmmdc(b,a%b);
}

int main()
{
    int a,b;
    scanf("%d%d",&a,&b);
    printf("%d\n",cmmdc(a,b));
    return 0;
}
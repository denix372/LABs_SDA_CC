#include <stdio.h>

long int pow(int a, int n)
{
    if(n==0) return 1;
    else if(n==1) return a;
    else 
    {
        if(n%2==0) return pow(a,n/2)*pow(a,n/2);
        else if(n%2!=0) return a*pow(a,n/2)*pow(a,n/2);
    }
}

int main()
{
    int n,a;
    scanf("%d%d",&a,&n);
    printf("%ld",pow(a,n));
    return 0;
}
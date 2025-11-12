#include <stdio.h>
long long int prod(int n, int *v)
{
    if(n==0) return 1;
    else return v[n-1]*prod(n-1,v);
}

int main()
{
    int n,v[100];
    scanf("%d",&n);
    for(int i=0;i<n;i++) 
        scanf("%d",&v[i]);
    printf("%lld\n",prod(n,v));
    return 0;
}
#include <stdio.h>

int suma(int n, int *v)
{
    if(n==0) return 0;
    else return v[n-1] + suma(n-1,v);
}


int main()
{
    int v[100],i,n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    printf("%d\n", suma(n, v));
    return 0;
    
}
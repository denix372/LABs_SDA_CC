#include <stdio.h>

int nr(int n, int *v, int x)
{
    if(n==0) return 0;
    else if(v[n-1]>=x) return 1+nr(n-1,v,x);
    else return nr(n-1,v,x);
}

int main()
{
    int n,v[100],x;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    scanf("%d",&x);
    printf("%d", nr(n,v,x) );
    return 0;
}
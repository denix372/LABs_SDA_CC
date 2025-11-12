#include <stdio.h>

int val(int n, int *v, int x)
{
    if(n==0) return 0;
    else if(v[n-1]==x) return 1+ val(n-1, v, x);
    else return val(n-1, v, x);
}

int main()
{
    int n,v[100],x;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    scanf("%d",&x);
    printf("%d\n",val(n,v,x));
    return 0;
}
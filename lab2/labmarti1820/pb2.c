#include <stdio.h>
//memorizare
int f(int n, int *v)
{
    if(n<=2) return 1;
    if(v[n]!=-1) return v[n];

    v[n] = f(n-1,v) + f(n-2,v) + f(n-3,v);
    return v[n];
}

int main()
{
    int n, v[100];
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        v[i]=-1;
    printf("%d\n", f(n));
    return 0;
}
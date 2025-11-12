#include <stdio.h>

int comb(int n, int k)
{
    if(k==0 || n==k) return 1;
    else return comb(n-1,k-1) + comb(n-1,k);
}

int main()
{
    int n, k;
    scanf("%d%d",&n,&k);
    printf("%d\n",comb(n,k));
    return 0;
}
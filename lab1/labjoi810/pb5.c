#include <stdio.h>
#include <limits.h>

int minmaxsum(int n, int *x, int *mini, int *maxi, int *sum)
{
    if(n==0) return 0;
    else
    {
        if(x[n-1]>*maxi) *maxi=x[n-1];
        if(x[n-1]<*mini) *mini=x[n-1];
        *sum+=x[n-1];
        return minmaxsum(n-1,x,mini,maxi,sum);
    }
}

int main()
{
    int n,x[100],mini=INT_MAX,maxi=INT_MIN,sum=0;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&x[i]);
    minmaxsum(n,x,&mini,&maxi,&sum);
    printf("%d %d %d\n",mini,maxi,sum);
    return 0;
}
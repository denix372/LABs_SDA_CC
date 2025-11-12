#include <stdio.h>

int sumD_I(int *v, int st, int dr)
{
    if(st==dr) return v[st];
    int mij=(st+dr)/2;
    int sums= sumD_I(v,st,mij);
    int sumd= sumD_I(v,mij+1,dr);
    return sums+sumd;
}

int main()
{
    int v[100],n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    printf("%d\n",sumD_I(v,0,n-1));
    return 0;
}
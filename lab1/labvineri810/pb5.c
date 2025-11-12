#include <stdio.h>

int minmax(int *v, int st, int dr, int *min, int *max)
{
    if(st==dr)
    {
        *min=v[st];
        *max=v[dr];
    }
    else if(dr==st +1)
    {
        if(v[st] < v[dr])
        {
            *min=v[st];
            *max=v[dr];
        }
        else
        {
            *min=v[dr];
            *max=v[st];
        }
    }
    else 
    {
        int mij=(st+dr)/2;
        int min1,max1,min2,max2;
        minmax(v,st,mij, &min1, &max1);
        minmax(v,mij+1,dr, &min2, &max2);

        if(min1<min2) *min=min1;
        else *min=min2;
        if(max1<max2) *max=max2;
        else *max=max1;

    }
}

int main()
{
    int v[100],n;
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    int min, max;
    minmax(v,0,n-1,&min,&max);
    printf("%d %d\n",min,max);
    return 0;

}
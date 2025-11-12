#include <stdio.h>

int pal(int *v, int st, int dr)
{
    if(st<=dr)
    {
        if(v[st] != v[dr]) return 0;
        return pal(v,st+1, dr-1);
    }
    return 1;
}

int main()
{
    int n, v[100];
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    if( pal(v,0,n-1)==0) printf("Nu e pal\n");
    else printf("E pal\n");
    return 0;
}
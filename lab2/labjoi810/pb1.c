#include <stdio.h>

int binarySearch(int *v, int st, int dr, int x)
{
    while( st <= dr)
    {
        int mij = (st + dr)/2;
        if(x== v[mij])
            return mij;
        else if(x< v[mij])
            dr= mij-1;
        else st=mij+1;
    }
    return -1;
}

void xapearrancesiny(int *x, int *y,int n, int m)
{
    for(int i=0;i<m;i++)
    {
        int rez=binarySearch(x,0,n-1,y[i]);
        if(rez==-1) printf("0 ");
            else printf("1 ");
    }
    printf("\n");
}

int main()
{
    int n,m,x[100],y[100];
    scanf("%d",&n);
    for(int i=0;i<n;i++)
        scanf("%d",&x[i]);
    scanf("%d",&m);
    for(int i=0;i<m;i++)
        scanf("%d",&y[i]);
    xapearrancesiny(x,y,n,m);
    return 0;

}
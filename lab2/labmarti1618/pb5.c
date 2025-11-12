#include <stdio.h>

int findRotationPoint(int v[],int n)
{
    int st=0, dr= n-1;
    while(st<dr)
    {
        int mij= (st + dr)/2;
        if(v[mij] > v[dr])
            st = mij+1;
        else dr = mij;
    }
    return st;
}

int binarySearch(int v[], int st, int dr, int target)
{
    while(st <=  dr)
    {
        int mij= st + (dr -st)/2;
        if(v[mij]== target)
            return mij;
        else if(v[mij]< target)
            st= mij + 1;
        else dr = mij -1;
    }
    return -1;
}

int searchInRotatedArray(int v[], int n, int target)
{
    int rotationPoint= findRotationPoint(v,n);
    if(rotationPoint == 0)
        return binarySearch(v,0,n-1,target);
    if(target >= v[0])
        return binarySearch(v,0, rotationPoint -1, target);
    else return binarySearch(v, rotationPoint, n-1, target);
}

int main()
{
    int n, target, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%d", &v[i]);
    scanf("%d", &target);

    printf("%d", searchInRotatedArray(v,n,target));
    return 0;
}
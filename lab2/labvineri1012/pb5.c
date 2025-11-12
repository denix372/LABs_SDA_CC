#include <stdio.h>

void factoriprimi(int n, int div)
{
    if(n==1) 
        return;

    if(n%div==0)
    {
        printf("%d ", div);
        factoriprimi(n/div,div);
    }
    else factoriprimi(n, div+1);
}

int main()
{
    int n;
    scanf("%d",&n);
    factoriprimi(n, 2);
    printf("\n");
    return 0;

}
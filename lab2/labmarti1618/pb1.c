#include <stdio.h>
//Complixitate O(2^n)
int fibo(int n)
{
    int a=0,b=1;
    if(n==0) return 0;
    else if(n==1) return 1;
    else return fibo(n-1)+fibo(n-2);
}

int main()
{
    int n;
    scanf("%d",&n);
    printf("%d\n",fibo(n));
    return 0;

}
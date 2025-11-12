#include <stdio.h>
//memorizare
int fibo(int n, int v[])
{
    if (n <= 1)
        return n;
    
    if (v[n] != -1)
        return v[n];
    
    v[n] = fibo(n - 1, v) + fibo(n - 2, v);
    return v[n];
}

int main()
{
    int n;
    scanf("%d", &n);
    int v[n + 1];
    
    for (int i = 0; i <= n; i++)
        v[i] = -1;
    
    printf("%d\n", fibo(n, v));
    return 0;
}

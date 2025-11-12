#include <stdio.h>

int n, x[100];
void afis(int k){
    printf("{ ");
    for(int i=1 ; i<=k ; ++i)
        printf("%d ",x[i]);
    printf("}\n");
}
int valid(int k){
    if(k == 1)
        return 1;
    if(x[k] > x[k-1])
        return 1;
    return 0;
}
void back(int k){
    for(int i=1;i<=n;++i)
    {
        x[k]=i;
        if(valid(k))
        {
            afis(k);
            back(k+1);
        }
    }
}
int main() {
    scanf("%d", &n);
    back(1);
    return 0;
}

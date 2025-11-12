#include <stdio.h>
//Cautarea al k-lea cel mai mare element dinttr un sir


void swap(int *a, int *b) {
    int aux = *a;
    *a = *b;
    *b = aux;
}

int partition(int *v, int st, int dr) {
    int pivot=v[dr];
    int i=st;
    for(int j=st;j<dr;j++){
        if(v[j] >= pivot) { //Mai mare!
            swap(&v[i],&v[j]);
            i++;
        }
    }
    swap(&v[i],&v[dr]);
    return i;
}

int quickSelect(int v[], int st, int dr, int k){
    if(st<=dr){
        int poz= partition(v,st,dr);
        if( poz == dr - k +1  ) return v[poz]; //!
        else if(poz > dr - k +1 ) //Cautam la poz n-k c m M elem
            return quickSelect(v,st, poz -1, k);
        else 
            return quickSelect(v,poz+1,dr,k);
    }
    return -1;
}

int main()
{
    int n,k,v[100];
    scanf("%d%d",&n,&k);
    for(int i=0;i<n;i++)
        scanf("%d",&v[i]);
    printf("elementul %d-lea c m mare el din sir este %d\n", k,quickSelect(v, 0, n-1 , k)); //Diferenta
    return 0;
}
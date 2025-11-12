#include <stdio.h>
#include <stdlib.h>

int hash_function(long long CNP){
    int i, sum=0;
    for(i=0;i<10;i++){
        sum += (i+1)*(CNP%10);
        CNP = CNP/10;
    }
    return sum%10 + 1;
}

int main(){
    printf("%d\n", hash_function(5339422800));
}
#include <stdio.h>

void hanoi(int n, char a, char b, char c) {
    if (n == 1) printf("Mut discul de pe tija %c pe tija %c\n", a, c);
    else {
    hanoi(n - 1, a, c, b);
    printf("Mut discul de pe tija %c pe tija %c\n", a, c);
    hanoi(n - 1, b, a, c);  
   }
}   

int main(void) {
    int n;
    printf("Introduceti numarul de discuri n = ");
    scanf("%d", &n);
    hanoi(n, 'a', 'b', 'c');
}
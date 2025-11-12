#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int numDigits(int num) {
    return num == 0 ? 1 : (int)log10(num) + 1;
}

void splitNumber(int num, int *a1, int *a2, int n) {
    int divisor = (int)pow(10, n / 2);
    *a1 = num / divisor;
    *a2 = num % divisor;
}

int multiply(int a, int b) {
    if (a < 10 || b < 10)
        return a * b;

    int n1 = numDigits(a);
    int n2 = numDigits(b);
    int n = (n1 > n2) ? n1 : n2;
    if (n % 2 != 0) 
        n++;  // Asigurăm că n este par pentru a simplifica împărțirea

    int a1, a2, b1, b2;
    splitNumber(a, &a1, &a2, n);
    splitNumber(b, &b1, &b2, n);

    int p = multiply(a1, b1);           
    int q = multiply(a2, b2);           
    int r = multiply(a1 + a2, b1 + b2); 

    return (int)(p * pow(10, n) + (r - p - q) * pow(10, n / 2) + q);
}

int main() {
    int a, b;
    printf("Introduceți două numere: ");
    scanf("%d %d", &a, &b);

    int result = multiply(a, b);
    printf("Produsul celor două numere este: %d\n", result);

    return 0;
}

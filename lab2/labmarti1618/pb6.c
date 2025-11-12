#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Funcție pentru a găsi numărul de cifre al unui număr
int numDigits(int num) {
    return num == 0 ? 1 : (int)log10(num) + 1;
}

// Funcție pentru a împărți un număr în două jumătăți
void splitNumber(int num, int *a1, int *a2, int n) {
    int divisor = (int)pow(10, n / 2);
    *a1 = num / divisor;
    *a2 = num % divisor;
}

// Funcție pentru a calcula produsul a două numere folosind metoda divide et impera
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

    int p = multiply(a1, b1);           // Apel recursiv 1
    int q = multiply(a2, b2);           // Apel recursiv 2
    int r = multiply(a1 + a2, b1 + b2); // Apel recursiv 3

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

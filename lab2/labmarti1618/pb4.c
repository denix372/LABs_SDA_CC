#include <stdio.h>
#include <math.h>

double binarySearchSqrt(double n, double st, double dr, double precision) {
    double mid = (st + dr) / 2.0;
    double guess = mid * mid;

    if (fabs(guess - n) < precision) 
        return mid;

    if (guess < n) 
        return binarySearchSqrt(n, mid, dr, precision);
    else 
        return binarySearchSqrt(n, st, mid, precision);
    
}

int main() {
    double n;
    scanf("%lf", &n);
    printf("%.3lf\n", binarySearchSqrt(n, 0, n, 0.001));
    return 0;
}

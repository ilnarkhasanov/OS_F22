#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(){
    int a;
    unsigned short b;
    signed long c;
    float d;
    double e;

    a = INT_MAX;
    b = USHRT_MAX;
    c = LONG_MAX;
    d = FLT_MAX;
    e = DBL_MAX;

    printf("Size of integer variable: %lu\n", sizeof(a));
    printf("Value of integer variable: %d \n\n", a);

    printf("Size of unsigned short integer variable: %lu\n", sizeof(b));
    printf("Value of unsigned short integer variable: %hu \n\n", b);

    printf("Size of signed long integer variable: %lu\n", sizeof(c));
    printf("Value of signed long integer variable: %ld \n\n", c);

    printf("Size of float variable: %lu\n", sizeof(d));
    printf("Value of float variable: %.6f \n\n", d);

    printf("Size of double variable: %lu\n", sizeof(e));
    printf("Value of double variable: %f \n\n", e);
}
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#define N 10

double f(double x)
{
    return x*x - pow(cos(x+1), 2);
}

int main(void)
{
    float a[N], old;
    double b[100], sum = 0, pos = 0, neg = 0;
    int i, p = 0, m = 0, n, c[1000], even = 0, plus = 0;

    puts("Enter 10 numbers");
    for (i = 0; i < N; i++)
        if (scanf("%f", &a[i]) != 1) return 1;

    puts("  i       old       new");
    for (i = 0; i < N; i++) {
        old = a[i];
        a[i] /= 10;
        sum += a[i];
        printf("%3d %9g %9g\n", i+1, old, a[i]);
    }
    printf("Mean = %g\n", sum/N);

    for (i = 0; i < 100; i++) {
        b[i] = f(0.1 + 2.1*i/99);
        if (b[i] > 0) {
            pos += b[i];
            p++;
        }
        if (b[i] < 0) {
            neg += b[i];
            m++;
        }
    }
    printf("B: positive %d sum %g, negative %d sum %g", p, pos, m, neg);
    if (p) printf(", positive mean %g", pos/p);

    printf("\nNumber of integers (1-1000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) return 1;
    for (i = 0; i < n; i++) {
        if (scanf("%d", &c[i]) != 1) return 1;
        if (c[i] % 2 == 0) even++;
        if (c[i] > 0) plus++;
    }
    if (plus) printf("Even / positive = %g\n", (double)even/plus);
    else puts("No positive numbers");
    return 0;
}

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <math.h>
#define N 10

double f(double x)
{
    return x*x - pow(cos(x+1), 2);
}

int operation(void)
{
    int k;
    puts("1. Удвоить             2. Прибавить 1 к каждому второму");
    puts("3. Обнулить минусы     4. Возвести в квадрат");
    puts("5. Разделить на 10     6. Сменить знак");
    puts("7. Вычесть число       8. Отбросить дробную часть");
    puts("9. Чётные заменить на 1   10. Округлить вверх");
    puts("11. Прибавить последний   12. Заменить нули номерами");
    printf("Номер операции: ");
    if (scanf("%d", &k) != 1 || k < 1 || k > 12) return 0;
    return k;
}

double change(double x, int i, int k, double c)
{
    switch (k) {
    case 1: return 2*x;
    case 2: return x + i%2;
    case 3: return x < 0 ? 0 : x;
    case 4: return x*x;
    case 5: return x/10;
    case 6: return -x;
    case 7: return x-c;
    case 8: return trunc(x);
    case 9: return fmod(x,2) == 0 ? 1 : x;
    case 10: return ceil(x);
    case 11: return x+c;
    case 12: return x == 0 ? i+1 : x;
    }
    return x;
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    float a[N], old;
    double b[100], sum = 0, pos = 0, neg = 0;
    int i, p = 0, m = 0, n, c[1000], even = 0, plus = 0;

    puts("Введите 10 чисел");
    for (i = 0; i < N; i++)
        if (scanf("%f", &a[i]) != 1) return 1;

    int k = operation();
    double add = a[N-1];
    if (!k) return 1;
    if (k == 7) {
        printf("Вычитаемое: ");
        if (scanf("%lf",&add) != 1) return 1;
    }
    puts("  №   Исходное    Новое");
    for (i = 0; i < N; i++) {
        old = a[i];
        a[i] = (float)change(old,i,k,add);
        sum += a[i];
        printf("%3d %9g %9g\n", i+1, old, a[i]);
    }
    printf("Среднее после обработки = %g\n", sum/N);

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
    printf("B: положительных %d, сумма %g, отрицательных %d, сумма %g", p, pos, m, neg);
    if (p) printf(", среднее положительных %g", pos/p);

    printf("\nВариант 23. Количество целых чисел (1-1000): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000) return 1;
    puts("Введите целые числа");
    for (i = 0; i < n; i++) {
        if (scanf("%d", &c[i]) != 1) return 1;
        if (c[i] % 2 == 0) even++;
        if (c[i] > 0) plus++;
    }
    if (plus) printf("Чётных / положительных = %g\n", (double)even/plus);
    else puts("Нет положительных чисел");
    return 0;
}

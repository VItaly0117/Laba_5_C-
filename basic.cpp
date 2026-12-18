// Автор: Віталій. Прості функції: модуль, округлення, залишок, факторіал, градуси/радіани.

#include "mymath.h"

// my_abs: модуль числа.
// Якщо x від'ємне - міняємо знак, інакше повертаємо як є.
double my_abs(double x) {
    if (x < 0) return -x;
    return x;
}

// my_floor: округлення вниз до найближчого цілого, яке не більше за x.
// Приклад: floor(2.7) = 2, floor(-1.5) = -2.
// Перетворення в long long відкидає дробову частину (округлює до нуля),
// тому для від'ємних дробових чисел потрібно додатково відняти 1.
double my_floor(double x) {
    if (x != x || x > 4e15 || x < -4e15) return x;  // NaN або вже ціле число
    double d = (double)(long long)x;                // відкидаємо дробову частину
    if (d > x) d = d - 1;                           // для від'ємних треба -1
    return d;
}

// my_ceil: округлення вгору до найближчого цілого, яке не менше за x.
// Приклад: ceil(1.2) = 2, ceil(-1.5) = -1.
// Відкидаємо дробову частину, а для додатних дробових чисел додаємо 1.
double my_ceil(double x) {
    if (x != x || x > 4e15 || x < -4e15) return x;
    double d = (double)(long long)x;
    if (d < x) d = d + 1;
    return d;
}

// my_trunc: відкидає дробову частину (округлення до нуля).
// Приклад: trunc(2.7) = 2, trunc(-2.7) = -2.
// Для додатних це floor, для від'ємних - ceil.
double my_trunc(double x) {
    if (x >= 0) return my_floor(x);
    return my_ceil(x);
}

// my_fmod: залишок від ділення x на y (знак такий самий, як у x).
// Приклад: fmod(7.5, 2) = 1.5.
// Формула: x - y * trunc(x / y). Якщо y = 0, результат не визначений (NaN).
double my_fmod(double x, double y) {
    if (y == 0) return NAN;
    return x - y * my_trunc(x / y);
}

// my_factorial: факторіал n! = 1 * 2 * ... * n (0! = 1).
// Повертаємо double, бо вже 20! не вміщається у звичайний int.
double my_factorial(int n) {
    double result = 1;
    for (int i = 2; i <= n; i++) result = result * i;
    return result;
}

// my_radians: переводить градуси в радіани (180 градусів = PI радіан).
double my_radians(double deg) { return deg * PI / 180.0; }

// my_degrees: переводить радіани в градуси.
double my_degrees(double rad) { return rad * 180.0 / PI; }

// mymath.h - спільний заголовок: константи і оголошення всіх функцій.
// Кожна функція реалізована у своєму файлі (див. README.md).
#pragma once

#include <math.h>   // тільки для порівняння (sin, cos, ...), NAN та INFINITY

const double PI = 3.14159265358979323846;
const double E = 2.71828182845904523536;
const double LN2 = 0.69314718055994530942;
const double LN10 = 2.30258509299404568402;
const double EPS = 1e-17;   // точність, з якою зупиняємо ряди

// basic.cpp (Женя)
double my_abs(double x);
double my_floor(double x);
double my_ceil(double x);
double my_trunc(double x);
double my_fmod(double x, double y);
double my_factorial(int n);
double my_radians(double deg);
double my_degrees(double rad);

// power_log.cpp (Віталій)
double my_sqrt(double x);
double my_exp(double x);
double my_log(double x);
double my_log10(double x);
double my_log2(double x);
double my_pow(double x, double y);

// trig.cpp (Максим)
double my_reduce_angle(double x);
double my_sin(double x);
double my_cos(double x);
double my_tan(double x);
double my_atan(double x);
double my_asin(double x);
double my_acos(double x);
double my_sinh(double x);
double my_cosh(double x);
double my_tanh(double x);

// tests.cpp (Максим): повертає кількість перевірок, що не пройшли
int run_tests();

// bench.cpp (Женя)
void run_benchmark();

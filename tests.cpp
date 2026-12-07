// Автор: Максим. Частина 2: перевірка правильності.

#include <stdio.h>
#include "mymath.h"

// ====================== Частина 2: перевірка ======================

int total = 0;    // скільки перевірок зроблено
int failed = 0;   // скільки не пройшло

// is_close: перевіряє, чи майже рівні числа a і b (дробові числа не можна
// порівнювати через ==, бо є похибки округлення).
// Рівними вважаємо, якщо різниця не більша за tol (абсолютна)
// або не більша за tol відносно b. NaN дорівнює NaN, нескінченність - собі.
bool is_close(double a, double b, double tol) {
    if (a != a && b != b) return true;          // обидва NaN
    if (a == INFINITY || a == -INFINITY || b == INFINITY || b == -INFINITY) return a == b;
    double diff = fabs(a - b);
    return diff <= tol || diff <= tol * fabs(b);
}

// test1: порівнює мою функцію my_f зі стандартною std_f.
// Перебирає 201 значення x рівномірно від from до to і викликає обидві функції.
// Якщо результати відрізняються більше ніж на tol - виводить повідомлення про помилку.
void test1(const char* name, double (*my_f)(double), double (*std_f)(double),
           double from, double to, double tol) {
    for (int i = 0; i <= 200; i++) {
        double x = from + (to - from) * i / 200;
        total++;
        if (!is_close(my_f(x), std_f(x), tol)) {
            failed++;
            printf("ПОМИЛКА %s(%.10g): моє=%.15g, стандартне=%.15g\n", name, x, my_f(x), std_f(x));
        }
    }
}

// test_value: перевіряє один результат: got - що отримали, expected - що очікували.
// what - текст для повідомлення, наприклад "sqrt(144)".
void test_value(const char* what, double got, double expected, double tol) {
    total++;
    if (!is_close(got, expected, tol)) {
        failed++;
        printf("ПОМИЛКА %s: отримано %.15g, очікувалось %.15g\n", what, got, expected);
    }
}

// run_tests: запускає всі тести (порівняння зі стандартною бібліотекою,
// відомі значення, некоректні вхідні дані) і виводить підсумок.
int run_tests() {
    printf("=== ТЕСТИ ===\n");

    // порівняння зі стандартною бібліотекою
    test1("sin",   my_sin,   sin,   -100, 100, 1e-10);
    test1("cos",   my_cos,   cos,   -100, 100, 1e-10);
    test1("tan",   my_tan,   tan,   -1.5, 1.5, 1e-10);
    test1("atan",  my_atan,  atan,  -1000, 1000, 1e-12);
    test1("asin",  my_asin,  asin,  -1, 1, 1e-12);
    test1("acos",  my_acos,  acos,  -1, 1, 1e-12);
    test1("sinh",  my_sinh,  sinh,  -10, 10, 1e-12);
    test1("cosh",  my_cosh,  cosh,  -10, 10, 1e-12);
    test1("tanh",  my_tanh,  tanh,  -10, 10, 1e-12);
    test1("sqrt",  my_sqrt,  sqrt,  0, 1e8, 1e-12);
    test1("exp",   my_exp,   exp,   -50, 50, 1e-12);
    test1("log",   my_log,   log,   0.001, 1e9, 1e-12);
    test1("log10", my_log10, log10, 0.001, 1e9, 1e-12);
    test1("log2",  my_log2,  log2,  0.001, 1e9, 1e-12);
    test1("floor", my_floor, floor, -1000, 1000, 0);
    test1("ceil",  my_ceil,  ceil,  -1000, 1000, 0);
    test1("trunc", my_trunc, trunc, -1000, 1000, 0);
    test1("fabs",  my_abs,   fabs,  -1000, 1000, 0);

    // pow і fmod мають два аргументи, тому перевіряємо окремо
    for (int i = 0; i <= 200; i++) {
        double x = 0.1 + 10.0 * i / 200;
        double y = -5 + 10.0 * i / 200;
        total++;
        if (!is_close(my_pow(x, y), pow(x, y), 1e-12)) {
            failed++;
            printf("ПОМИЛКА pow(%g, %g): моє=%.15g, стандартне=%.15g\n", x, y, my_pow(x, y), pow(x, y));
        }
    }
    test_value("pow(-2, 3)", my_pow(-2, 3), -8, 1e-15);
    test_value("pow(2, -3)", my_pow(2, -3), 0.125, 1e-15);
    test_value("pow(5, 0)", my_pow(5, 0), 1, 0);
    test_value("fmod(7.5, 2)", my_fmod(7.5, 2), 1.5, 1e-12);
    test_value("fmod(-7.5, 2)", my_fmod(-7.5, 2), -1.5, 1e-12);

    // відомі значення
    test_value("sin(0)", my_sin(0), 0, 1e-15);
    test_value("cos(0)", my_cos(0), 1, 1e-15);
    test_value("sin(PI/2)", my_sin(PI / 2), 1, 1e-15);
    test_value("cos(PI)", my_cos(PI), -1, 1e-15);
    test_value("exp(0)", my_exp(0), 1, 1e-15);
    test_value("log(E)", my_log(E), 1, 1e-15);
    test_value("log10(1000)", my_log10(1000), 3, 1e-14);
    test_value("sqrt(0)", my_sqrt(0), 0, 0);
    test_value("sqrt(144)", my_sqrt(144), 12, 1e-14);
    test_value("floor(-1.5)", my_floor(-1.5), -2, 0);
    test_value("ceil(-1.5)", my_ceil(-1.5), -1, 0);
    test_value("ceil(1.2)", my_ceil(1.2), 2, 0);
    test_value("radians(180)", my_radians(180), PI, 1e-15);
    test_value("degrees(PI)", my_degrees(PI), 180, 1e-15);
    test_value("factorial(5)", my_factorial(5), 120, 0);
    test_value("factorial(0)", my_factorial(0), 1, 0);

    // некоректні значення
    test_value("sqrt(-1)", my_sqrt(-1), NAN, 0);
    test_value("log(-5)", my_log(-5), NAN, 0);
    test_value("log(0)", my_log(0), -INFINITY, 0);
    test_value("asin(2)", my_asin(2), NAN, 0);
    test_value("acos(-1.5)", my_acos(-1.5), NAN, 0);
    test_value("pow(-2, 0.5)", my_pow(-2, 0.5), NAN, 0);
    test_value("pow(0, -1)", my_pow(0, -1), INFINITY, 0);
    test_value("fmod(1, 0)", my_fmod(1, 0), NAN, 0);
    test_value("exp(1000)", my_exp(1000), INFINITY, 0);
    test_value("exp(-1000)", my_exp(-1000), 0, 0);

    printf("Перевірок: %d, не пройшло: %d\n\n", total, failed);
    return failed;
}

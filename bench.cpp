// Автор: Віталій. Частина 3: порівняння швидкості.

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "mymath.h"

// ====================== Частина 3: швидкість ======================

const int N = 1000000;    // скільки разів викликаємо кожну функцію
const int REPEAT = 5;     // робимо кілька запусків і беремо найкращий час
double xs[N];             // вхідні числа
double ys[N];             // другий аргумент (для pow і fmod)

// random_between: випадкове дробове число з проміжку [a, b].
double random_between(double a, double b) {
    return a + (b - a) * rand() / RAND_MAX;
}

// fill: заповнює масив xs випадковими числами з проміжку [a, b].
void fill(double a, double b) {
    for (int i = 0; i < N; i++) xs[i] = random_between(a, b);
}

// time_func1: вимірює, скільки мілісекунд функція f викликається для всіх xs.
// Робимо REPEAT запусків і повертаємо найкращий (найменший) час.
double time_func1(double (*f)(double)) {
    double best = 1e30;
    for (int r = 0; r < REPEAT; r++) {
        double sum = 0;   // накопичуємо результат, щоб компілятор не викинув виклики
        clock_t start = clock();
        for (int i = 0; i < N; i++) sum += f(xs[i]);
        double ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
        if (sum == 12345.678) printf(" ");   // ніколи не виконається
        if (ms < best) best = ms;
    }
    return best;
}

// time_func2: те саме, що time_func1, але для функції з двома аргументами
// (pow, fmod): перший аргумент береться з xs, другий з ys.
double time_func2(double (*f)(double, double)) {
    double best = 1e30;
    for (int r = 0; r < REPEAT; r++) {
        double sum = 0;
        clock_t start = clock();
        for (int i = 0; i < N; i++) sum += f(xs[i], ys[i]);
        double ms = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
        if (sum == 12345.678) printf(" ");
        if (ms < best) best = ms;
    }
    return best;
}

// max_error1: знаходить найбільшу відносну похибку моєї функції порівняно
// зі стандартною (перевіряємо кожне 50-те значення з xs).
double max_error1(double (*my_f)(double), double (*std_f)(double)) {
    double err = 0;
    for (int i = 0; i < N; i += 50) {
        double a = my_f(xs[i]), b = std_f(xs[i]);
        double diff = fabs(a - b);
        if (fabs(b) > 1e-9) diff = diff / fabs(b);
        if (diff > err) err = diff;
    }
    return err;
}

// bench1: порівняння моєї і стандартної функції з одним аргументом на числах з [from, to].
// Друкує рядок таблиці: похибка, час стандартної, час моєї, у скільки разів повільніше.
void bench1(const char* name, double (*my_f)(double), double (*std_f)(double), double from, double to) {
    fill(from, to);
    double err = max_error1(my_f, std_f);
    double t_std = time_func1(std_f);
    double t_my = time_func1(my_f);
    printf("%-8s %14.2e %10.2f %12.2f %9.1fx\n", name, err, t_std, t_my, t_my / t_std);
}

// run_benchmark: порівняння швидкості і точності всіх функцій, друкує таблицю.
void run_benchmark() {
    printf("=== ШВИДКІСТЬ (%d викликів, мс) ===\n", N);
    printf("%-8s %14s %10s %12s %10s\n", "функція", "похибка", "стандарт", "моя", "повільніше");

    bench1("sin",   my_sin,   sin,   -100, 100);
    bench1("cos",   my_cos,   cos,   -100, 100);
    bench1("tan",   my_tan,   tan,   -1.5, 1.5);
    bench1("atan",  my_atan,  atan,  -50, 50);
    bench1("asin",  my_asin,  asin,  -1, 1);
    bench1("acos",  my_acos,  acos,  -1, 1);
    bench1("sinh",  my_sinh,  sinh,  -20, 20);
    bench1("cosh",  my_cosh,  cosh,  -20, 20);
    bench1("tanh",  my_tanh,  tanh,  -20, 20);
    bench1("sqrt",  my_sqrt,  sqrt,  0, 1e6);
    bench1("exp",   my_exp,   exp,   -20, 20);
    bench1("log",   my_log,   log,   0.001, 1e6);
    bench1("log10", my_log10, log10, 0.001, 1e6);
    bench1("log2",  my_log2,  log2,  0.001, 1e6);
    bench1("floor", my_floor, floor, -1e6, 1e6);
    bench1("ceil",  my_ceil,  ceil,  -1e6, 1e6);
    bench1("fabs",  my_abs,   fabs,  -1e6, 1e6);

    // pow: x від 0.1 до 10, y від -5 до 5
    for (int i = 0; i < N; i++) {
        xs[i] = random_between(0.1, 10);
        ys[i] = random_between(-5, 5);
    }
    double err = 0;
    for (int i = 0; i < N; i += 50) {
        double a = my_pow(xs[i], ys[i]), b = pow(xs[i], ys[i]);
        double diff = fabs(a - b) / fabs(b);
        if (diff > err) err = diff;
    }
    double t_std = time_func2(pow);
    double t_my = time_func2(my_pow);
    printf("%-8s %14.2e %10.2f %12.2f %9.1fx\n", "pow", err, t_std, t_my, t_my / t_std);

    // fmod: x від -1000 до 1000, y від 0.5 до 10
    for (int i = 0; i < N; i++) {
        xs[i] = random_between(-1000, 1000);
        ys[i] = random_between(0.5, 10);
    }
    err = 0;
    for (int i = 0; i < N; i += 50) {
        double a = my_fmod(xs[i], ys[i]), b = fmod(xs[i], ys[i]);
        double diff = fabs(a - b);
        if (diff > err) err = diff;
    }
    t_std = time_func2(fmod);
    t_my = time_func2(my_fmod);
    printf("%-8s %14.2e %10.2f %12.2f %9.1fx\n", "fmod", err, t_std, t_my, t_my / t_std);
}

// Автор: Віталій. Корінь, експонента, логарифми, степінь.

#include "mymath.h"

// my_sqrt: квадратний корінь, метод Ньютона (метод дотичних).
// Беремо наближення g і щоразу уточнюємо його: g = (g + x/g) / 2.
// Для від'ємного x результат не визначений (NaN).
double my_sqrt(double x) {
    if (x < 0 || x != x) return NAN;
    if (x == 0 || x == INFINITY) return x;

    // зводимо x до проміжку [1, 4), щоб Ньютон збігався за кілька кроків
    // sqrt(x * 4^k) = sqrt(x) * 2^k
    double scale = 1;
    while (x >= 4) { x = x / 4; scale = scale * 2; }
    while (x < 1)  { x = x * 4; scale = scale / 2; }

    double g = (x + 1) / 2;                 // початкове наближення
    for (int i = 0; i < 60; i++) {
        double next = 0.5 * (g + x / g);    // формула Ньютона
        if (next == g) break;
        g = next;
    }
    return g * scale;
}

// my_exp: експонента e^x.
// Ряд Тейлора e^r = 1 + r + r^2/2! + r^3/3! + ... швидко збігається лише для малих r.
// Тому розкладаємо x = k*ln2 + r, де r маленьке, тоді e^x = 2^k * e^r.
// Занадто великі x дають INFINITY, занадто малі - 0.
double my_exp(double x) {
    if (x != x) return x;
    if (x > 709.78) return INFINITY;
    if (x < -745.2) return 0;

    int k = (int)my_floor(x / LN2 + 0.5);
    double r = x - k * LN2;                 // r маленьке, ряд збігається швидко

    double term = 1, sum = 1;
    for (int n = 1; n < 30; n++) {
        term = term * r / n;
        sum = sum + term;
        if (my_abs(term) < EPS) break;
    }

    // множимо на 2^k
    while (k > 0) { sum = sum * 2; k--; }
    while (k < 0) { sum = sum / 2; k++; }
    return sum;
}

// my_log: натуральний логарифм ln(x).
// Розкладаємо x = m * 2^e, де m близьке до 1, тоді ln(x) = e*ln2 + ln(m).
// ln(m) рахуємо рядом: 2*(z + z^3/3 + z^5/5 + ...), де z = (m-1)/(m+1).
// x < 0 дає NaN, x = 0 дає -INFINITY.
double my_log(double x) {
    if (x < 0 || x != x) return NAN;
    if (x == 0) return -INFINITY;
    if (x == INFINITY) return x;

    int e = 0;
    while (x >= 1.5)  { x = x / 2; e++; }
    while (x < 0.75)  { x = x * 2; e--; }

    double z = (x - 1) / (x + 1);
    double z2 = z * z;
    double term = z, sum = 0;
    for (int n = 1; n < 200; n += 2) {
        sum = sum + term / n;
        term = term * z2;
        if (my_abs(term) < EPS * 0.01) break;
    }
    return e * LN2 + 2 * sum;
}

// my_log10: десятковий логарифм. Формула переходу: log10(x) = ln(x) / ln(10).
double my_log10(double x) { return my_log(x) / LN10; }

// my_log2: двійковий логарифм. Формула переходу: log2(x) = ln(x) / ln(2).
double my_log2(double x) { return my_log(x) / LN2; }

// my_pow: x в степені y.
// Якщо y ціле - множимо у циклі, піднесенням у квадрат (швидко і точно).
// Інакше використовуємо x^y = e^(y * ln x) (тільки для x > 0).
double my_pow(double x, double y) {
    if (y == 0) return 1;
    if (x != x || y != y) return NAN;
    if (x == 0) {
        if (y < 0) return INFINITY;
        return 0;
    }

    // ціла степінь: піднесення у квадрат
    if (y == my_floor(y) && my_abs(y) < 1e15) {
        long long n = (long long)my_abs(y);
        double base = x, result = 1;
        while (n > 0) {
            if (n % 2 == 1) result = result * base;
            base = base * base;
            n = n / 2;
        }
        if (y < 0) return 1 / result;
        return result;
    }

    if (x < 0) return NAN;          // від'ємне число в дробовій степені
    return my_exp(y * my_log(x));   // x^y = e^(y*ln x)
}

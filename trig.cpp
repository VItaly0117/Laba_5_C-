// Автор: Максим. Тригонометричні та гіперболічні функції.

#include "mymath.h"

// my_reduce_angle: допоміжна функція, зводить кут до проміжку [-PI, PI].
// Синус і косинус періодичні (період 2*PI), тому віднімаємо зайві повні оберти.
// Так ряд Тейлора працює з невеликими числами і дає точний результат.
double my_reduce_angle(double x) {
    if (my_abs(x) > PI) x = x - 2 * PI * my_floor(x / (2 * PI) + 0.5);
    return x;
}

// my_sin: синус (кут у радіанах).
// Ряд Тейлора: sin x = x - x^3/3! + x^5/5! - ...
// Спочатку зводимо кут до [-PI/2, PI/2], де ряд збігається найшвидше.
double my_sin(double x) {
    if (x != x || x == INFINITY || x == -INFINITY) return NAN;
    x = my_reduce_angle(x);
    if (x > PI / 2) x = PI - x;         // sin(PI - x) = sin(x)
    else if (x < -PI / 2) x = -PI - x;

    double x2 = x * x;
    double term = x, sum = x;
    for (int n = 1; n < 20; n++) {
        term = term * (-x2) / ((2 * n) * (2 * n + 1));
        sum = sum + term;
        if (my_abs(term) < EPS) break;
    }
    return sum;
}

// my_cos: косинус (кут у радіанах).
// Ряд Тейлора: cos x = 1 - x^2/2! + x^4/4! - ...
// Косинус парний, тому беремо модуль кута; для кутів більших за PI/2
// користуємось формулою cos(PI - x) = -cos(x).
double my_cos(double x) {
    if (x != x || x == INFINITY || x == -INFINITY) return NAN;
    x = my_abs(my_reduce_angle(x));
    double sign = 1;
    if (x > PI / 2) { x = PI - x; sign = -1; }   // cos(PI - x) = -cos(x)

    double x2 = x * x;
    double term = 1, sum = 1;
    for (int n = 1; n < 20; n++) {
        term = term * (-x2) / ((2 * n - 1) * (2 * n));
        sum = sum + term;
        if (my_abs(term) < EPS) break;
    }
    return sign * sum;
}

// my_tan: тангенс = sin(x) / cos(x).
// Там, де cos(x) = 0, тангенс не існує (NaN).
double my_tan(double x) {
    double c = my_cos(x);
    if (c == 0) return NAN;
    return my_sin(x) / c;
}

// my_atan: арктангенс (результат у радіанах, від -PI/2 до PI/2).
// Ряд: atan x = x - x^3/3 + x^5/5 - ... добре збігається лише для малих x.
// Тому для x > 1 використовуємо atan(x) = PI/2 - atan(1/x),
// а потім двічі зменшуємо x формулою половинного кута.
double my_atan(double x) {
    if (x != x) return x;
    if (x < 0) return -my_atan(-x);
    if (x > 1) return PI / 2 - my_atan(1 / x);

    // двічі зменшуємо x: atan(x) = 2*atan(x / (1 + sqrt(1 + x^2)))
    x = x / (1 + my_sqrt(1 + x * x));
    x = x / (1 + my_sqrt(1 + x * x));

    double x2 = x * x;
    double term = x, sum = x;
    for (int n = 3; n < 200; n += 2) {
        term = term * (-x2);
        sum = sum + term / n;
        if (my_abs(term) < EPS * 0.01) break;
    }
    return 4 * sum;
}

// my_asin: арксинус, x має бути від -1 до 1 (інакше NaN).
// Виражаємо через арктангенс: asin(x) = atan(x / sqrt(1 - x^2)).
double my_asin(double x) {
    if (x != x || x < -1 || x > 1) return NAN;
    if (x == 1) return PI / 2;
    if (x == -1) return -PI / 2;
    return my_atan(x / my_sqrt(1 - x * x));
}

// my_acos: арккосинус, x має бути від -1 до 1 (інакше NaN).
// Формула: acos(x) = PI/2 - asin(x).
double my_acos(double x) {
    if (x != x || x < -1 || x > 1) return NAN;
    return PI / 2 - my_asin(x);
}

// my_sinh: гіперболічний синус sinh(x) = (e^x - e^(-x)) / 2.
double my_sinh(double x) {
    if (my_abs(x) < 0.1) {      // для малих x формула з exp втрачає точність
        double x2 = x * x;
        double term = x, sum = x;
        for (int n = 1; n < 10; n++) {
            term = term * x2 / ((2 * n) * (2 * n + 1));
            sum = sum + term;
        }
        return sum;
    }
    double ex = my_exp(x);
    return (ex - 1 / ex) / 2;
}

// my_cosh: гіперболічний косинус cosh(x) = (e^x + e^(-x)) / 2.
double my_cosh(double x) {
    double ex = my_exp(my_abs(x));
    return (ex + 1 / ex) / 2;
}

// my_tanh: гіперболічний тангенс tanh(x) = sinh(x) / cosh(x).
// Для |x| > 20 результат з точністю double вже дорівнює +1 або -1.
double my_tanh(double x) {
    if (x > 20) return 1;
    if (x < -20) return -1;
    return my_sinh(x) / my_cosh(x);
}

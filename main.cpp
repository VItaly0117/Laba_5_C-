// Автор: Віталій.

#include <stdlib.h>
#include "mymath.h"

// main: спочатку тести, потім порівняння швидкості.
// Програма повертає 0, якщо всі тести пройшли, і 1, якщо були помилки.
int main() {
    // Щоб українські літери коректно відображались у консолі Windows
    // (вмикаємо кодування UTF-8; на Linux/Mac цей рядок не потрібен)
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    int failed = run_tests();
    run_benchmark();
    return failed == 0 ? 0 : 1;
}

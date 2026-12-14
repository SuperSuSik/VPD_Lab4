/*
 * Проверка денежного типа и Q16.16.
 * Здесь показываем:
 *   - почему double неудобен для точных денег;
 *   - как работает Money (масштаб 100);
 *   - как работает Q16.16 (16 бит целая часть, 16 бит дробная).
 */

#include "fixed.h"

#include <stdio.h>

int main(void)
{
    /* ---------- Почему float/double не всегда точны ---------- */

    // 0.1 и 0.2 в двоичной системе хранятся приближённо.
    float f = 0.1f + 0.2f;
    double d = 0.1 + 0.2;

    printf("float  0.1 + 0.2 = %.9f\n", f);
    printf("double 0.1 + 0.2 = %.17f\n", d);
    printf("(0.1 + 0.2 == 0.3) -> %s\n\n",
           (d == 0.3) ? "true" : "false");

    /* ---------- Money ---------- */

    // Создаём суммы в копейках.
    Money a = money_from_parts(123, 45);   /* 123.45 */
    Money b = money_from_parts(10, 5);     /* 10.05 */
    Money c = money_from_cents(-250);      /* -2.50 */

    printf("a = ");
    money_print(a);
    printf("\nb = ");
    money_print(b);
    printf("\n");

    // Сложение и вычитание точные, потому что работаем с целыми копейками.
    printf("a + b = ");
    money_print(money_add(a, b));
    printf("\n");

    printf("a - b = ");
    money_print(money_sub(a, b));
    printf("\n");

    // Умножение на целое число (например, 3 товара).
    printf("a * 3 = ");
    money_print(money_mul_int(a, 3));
    printf("\n");

    printf("c = ");
    money_print(c);
    printf("\n\n");

    /* ---------- Q16.16 ---------- */

    // Переводим обычные числа в формат Q16.16.
    struct Q16 x = q16_from_double(1.5);
    struct Q16 y = q16_from_double(2.25);

    printf("x = ");
    q16_print(x);
    printf("\ny = ");
    q16_print(y);
    printf("\n");

    // Проверяем сложение.
    printf("x + y = ");
    q16_print(q16_add(x, y));
    printf("\n");

    // Проверяем умножение.
    printf("x * y = ");
    q16_print(q16_mul(x, y));
    printf("\n");

    /* Граница: максимальное значение чуть меньше 32768. */
    struct Q16 max_value = q16_from_double(32767.5);
    printf("max test = ");
    q16_print(max_value);
    printf("\n");

    return 0;
}

/*
 * Реализация денежного типа и Q16.16.
 */

#include "fixed.h"

#include <stdio.h>

/* ---------- Money ---------- */

/* Создаём деньги из копеек. Например, 250 копеек = 2.50. */
Money money_from_cents(int64_t cents)
{
    Money m;
    m.raw = cents;
    return m;
}

/* Создаём деньги из рублей и копеек.
   whole = рубли, frac = копейки. */
Money money_from_parts(int64_t whole, int64_t frac)
{
    Money m;
    // Переводим рубли в копейки и добавляем дробную часть.
    m.raw = whole * 100 + frac;   /* например, 123 и 45 -> 12345 */
    return m;
}

/* Сложение: просто складываем копейки. */
Money money_add(Money a, Money b)
{
    Money m;
    m.raw = a.raw + b.raw;
    return m;
}

/* Вычитание: просто вычитаем копейки. */
Money money_sub(Money a, Money b)
{
    Money m;
    m.raw = a.raw - b.raw;
    return m;
}

/* Умножение на целое число (например, количество товаров). */
Money money_mul_int(Money a, int64_t k)
{
    Money m;
    m.raw = a.raw * k;
    return m;
}

void money_print(Money m)
{
    int64_t whole = m.raw / 100;
    int64_t frac = m.raw % 100;

    /* Для отрицательных чисел берём модуль дробной части. */
    if (frac < 0)
        frac = -frac;

    printf("%lld.%02lld",
           (long long)whole,
           (long long)frac);
}

/* ---------- Q16.16 ---------- */

/* 2^16 = 65536 */
struct Q16 q16_from_double(double x)
{
    struct Q16 q;

    /* +0.5 или -0.5 - простое округление при переходе к целому. */
    if (x >= 0.0)
        q.raw = (int32_t)(x * 65536.0 + 0.5);
    else
        q.raw = (int32_t)(x * 65536.0 - 0.5);

    return q;
}

double q16_to_double(struct Q16 x)
{
    return (double)x.raw / 65536.0;
}

struct Q16 q16_add(struct Q16 a, struct Q16 b)
{
    struct Q16 q;
    q.raw = a.raw + b.raw;
    return q;
}

struct Q16 q16_mul(struct Q16 a, struct Q16 b)
{
    struct Q16 q;

    /*
     * Умножаем в int64_t, чтобы промежуточный результат не переполнил int32_t.
     * Затем сдвигаем на 16 бит: масштаб 2^16 * 2^16 = 2^32, а нужен 2^16.
     */
    q.raw = (int32_t)(((int64_t)a.raw * b.raw) >> 16);
    return q;
}

void q16_print(struct Q16 x)
{
    /* %f печатает как обычное число с плавающей точкой, но хранится целое. */
    printf("%.5f (raw = %d)", q16_to_double(x), x.raw);
}

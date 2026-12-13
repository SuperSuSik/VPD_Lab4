/*
 * Часть VI. Числа с фиксированной точкой.
 * Пункты 8.2 и 8.3 методички.
 */

#ifndef FIXED_H
#define FIXED_H

#include <stdint.h>

/* ---------- Деньги: масштаб 100 ----------
 *
 * raw = 12345 означает 123.45.
 * Вся арифметика идёт над целым raw, поэтому нет ошибок округления,
 * как у float/double.
 */

typedef struct {
    int64_t raw;      /* сумма в копейках */
} Money;

Money money_from_cents(int64_t cents);
Money money_from_parts(int64_t whole, int64_t frac);
Money money_add(Money a, Money b);
Money money_sub(Money a, Money b);
Money money_mul_int(Money a, int64_t k);   /* умножить на целое число */
void  money_print(Money m);

/* ---------- Q16.16 ----------
 *
 * int32_t: 16 бит на целую часть и 16 бит на дробную.
 * raw = 65536 означает 1.0, raw = 98304 означает 1.5.
 */

typedef struct {
    int32_t raw;
} Q16;

Q16    q16_from_double(double x);
double q16_to_double(Q16 x);
Q16    q16_add(Q16 a, Q16 b);
Q16    q16_mul(Q16 a, Q16 b);
void   q16_print(Q16 x);

#endif

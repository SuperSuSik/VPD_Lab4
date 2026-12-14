/*
 * Часть VIII. BigUInt - большое беззнаковое число
 * на непрерывном массиве 32-битных блоков (limbs).
 *
 * Число хранится "младшими вперёд":
 *   limbs[0] - самые младшие 32 бита,
 *   limbs[size - 1] - самые старшие.
 *
 * Например, число 2^32 + 5:
 *   limbs[0] = 5, limbs[1] = 1, size = 2.
 */

#ifndef BIGINT_H
#define BIGINT_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t *limbs;   // динамический массив 32-битных блоков
    size_t size;       // сколько блоков реально используется
    size_t capacity;   // сколько блоков уже выделено в памяти
} BigUInt;

/* Создать нулевое число. */
void bu_init(BigUInt *a);
/* Освободить память и обнулить поля. */
void bu_free(BigUInt *a);

/* Гарантировать место минимум для capacity блоков.
   Возвращает 0 при успехе, 1 при ошибке. */
int bu_reserve(BigUInt *a, size_t capacity);

/* Убрать незначащие старшие нули (0 хранится как size = 0). */
void bu_normalize(BigUInt *a);

/* Записать число из uint64_t. */
int bu_from_u64(BigUInt *a, uint64_t value);

/* dst = src. Возвращает 0 при успехе, 1 при ошибке. */
int bu_copy(BigUInt *dst, const BigUInt *src);

/* Сравнение: -1, 0 или 1. */
int bu_compare(const BigUInt *a, const BigUInt *b);

/* Для bu_add/bu_sub/bu_mul: result должен быть отдельным объектом,
   не совпадающим с a или b (иначе realloc может испортить входные данные). */

/* result = a + b. result не должен совпадать с a или b. */
int bu_add(BigUInt *result, const BigUInt *a, const BigUInt *b);

/* result = a - b при условии a >= b. */
int bu_sub(BigUInt *result, const BigUInt *a, const BigUInt *b);

/* result = a * b (школьное умножение, O(n^2)).
   result не должен совпадать с a или b. */
int bu_mul(BigUInt *result, const BigUInt *a, const BigUInt *b);

/* a = a * 2 (сдвиг влево на 1 бит). */
int bu_shl1(BigUInt *a);

int bu_is_zero(const BigUInt *a);

/* Печать в шестнадцатеричном виде (без префикса 0x).
   Ноль печатается как "0". */
void bu_print_hex(const BigUInt *a);

#endif

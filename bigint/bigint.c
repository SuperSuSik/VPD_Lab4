/*
 * Реализация BigUInt.
 */

#include "bigint.h"

#include <stdio.h>
#include <stdlib.h>

/* Инициализация числа.
 * В начале число пустое: памяти нет, размер 0.
 * Договоримся считать это нулём. */
void bu_init(BigUInt *a)
{
    a->limbs = NULL;    // указатель на массив блоков
    a->size = 0;        // сколько блоков используется
    a->capacity = 0;    // сколько блоков выделено
}

/* Освобождение памяти числа.
 * После free обнуляем поля, чтобы случайно не использовать старый адрес. */
void bu_free(BigUInt *a)
{
    free(a->limbs);    // free(NULL) безопасен
    a->limbs = NULL;
    a->size = 0;
    a->capacity = 0;
}

/* Гарантируем, что в массиве хватит места для capacity блоков.
 * Возвращаем 0 при успехе и 1 при ошибке. */
int bu_reserve(BigUInt *a, size_t capacity)
{
    // Если места уже хватает - ничего делать не нужно.
    if (a->capacity >= capacity)
        return 0;

    /*
     * Как и с realloc() для обычного массива: сначала tmp.
     * При ошибке старый блок остаётся жив, и мы его не теряем.
     */
    uint32_t *tmp = realloc(a->limbs, capacity * sizeof *tmp);

    if (tmp == NULL)
        return 1;   // память выделить не удалось

    // Переключаемся на новый блок памяти.
    a->limbs = tmp;
    a->capacity = capacity;
    return 0;
}

/* Убираем лишние старшие нули.
 * Например, 0005 должно стать 5.
 * Ноль представляем как size = 0. */
void bu_normalize(BigUInt *a)
{
    while (a->size > 0 && a->limbs[a->size - 1] == 0)
        --a->size;
}

int bu_from_u64(BigUInt *a, uint64_t value)
{
    if (value == 0) {
        a->size = 0;          /* ноль: 0 блоков */
        return 0;
    }

    size_t need = (value > 0xFFFFFFFFULL) ? 2 : 1;

    if (bu_reserve(a, need) != 0)
        return 1;

    a->limbs[0] = (uint32_t)(value & 0xFFFFFFFFULL);

    if (need == 2)
        a->limbs[1] = (uint32_t)(value >> 32);

    a->size = need;
    return 0;
}

int bu_copy(BigUInt *dst, const BigUInt *src)
{
    if (bu_reserve(dst, src->size) != 0)
        return 1;

    for (size_t i = 0; i < src->size; ++i)
        dst->limbs[i] = src->limbs[i];

    dst->size = src->size;
    return 0;
}

int bu_is_zero(const BigUInt *a)
{
    return a->size == 0;
}

/* Сравнение двух BigUInt.
 * Возвращает:
 *   1  если a > b
 *   0  если a == b
 *  -1  если a < b */
int bu_compare(const BigUInt *a, const BigUInt *b)
{
    // Если количество блоков разное, больше то число, где блоков больше.
    if (a->size != b->size)
        return (a->size > b->size) ? 1 : -1;

    /* Старшие блоки сравниваем первыми.
       i идёт вниз, потому что старший блок находится в конце массива. */
    for (size_t i = a->size; i > 0; --i) {
        if (a->limbs[i - 1] != b->limbs[i - 1])
            return (a->limbs[i - 1] > b->limbs[i - 1]) ? 1 : -1;
    }

    // Все блоки одинаковые.
    return 0;
}

int bu_add(BigUInt *result, const BigUInt *a, const BigUInt *b)
{
    size_t n = (a->size > b->size) ? a->size : b->size;

    /* Может появиться ещё один старший блок из-за переноса. */
    if (bu_reserve(result, n + 1) != 0)
        return 1;

    uint64_t carry = 0;

    for (size_t i = 0; i < n; ++i) {
        /*
         * uint64_t нужен потому, что два 32-битных числа и перенос
         * в сумме могут не поместиться в uint32_t.
         */
        uint64_t sum = carry;

        if (i < a->size)
            sum += a->limbs[i];

        if (i < b->size)
            sum += b->limbs[i];

        result->limbs[i] = (uint32_t)(sum & 0xFFFFFFFFULL);
        carry = sum >> 32;   /* старшие 32 бита - перенос */
    }

    result->limbs[n] = (uint32_t)carry;
    result->size = n + 1;
    bu_normalize(result);

    return 0;
}

int bu_sub(BigUInt *result, const BigUInt *a, const BigUInt *b)
{
    /* Вычитание определено только для a >= b. */
    if (bu_compare(a, b) < 0)
        return 1;

    if (bu_reserve(result, a->size) != 0)
        return 1;

    int64_t borrow = 0;

    for (size_t i = 0; i < a->size; ++i) {
        int64_t cur = (int64_t)a->limbs[i] - borrow;

        if (i < b->size)
            cur -= (int64_t)b->limbs[i];

        if (cur < 0) {
            cur += ((int64_t)1 << 32);   /* занимаем у старшего блока */
            borrow = 1;
        }
        else {
            borrow = 0;
        }

        result->limbs[i] = (uint32_t)cur;
    }

    result->size = a->size;
    bu_normalize(result);

    return 0;
}

int bu_mul(BigUInt *result, const BigUInt *a, const BigUInt *b)
{
    if (a->size == 0 || b->size == 0) {
        result->size = 0;
        return 0;
    }

    size_t n = a->size + b->size;

    if (bu_reserve(result, n) != 0)
        return 1;

    /* Начинаем с нуля: дальше будем прибавлять к блокам. */
    for (size_t i = 0; i < n; ++i)
        result->limbs[i] = 0;

    /* Школьное умножение "в столбик":
       берём блок a[i] и умножаем на все блоки b[j]. */
    for (size_t i = 0; i < a->size; ++i) {
        uint64_t carry = 0;

        for (size_t j = 0; j < b->size; ++j) {
            /*
             * Комментарий из методички: произведение двух uint32_t
             * и перенос удобно считать в uint64_t.
             * cur = старое значение + произведение + перенос.
             */
            uint64_t cur = (uint64_t)result->limbs[i + j]
                         + (uint64_t)a->limbs[i] * b->limbs[j]
                         + carry;

            /* Младшие 32 бита оставляем в текущем блоке. */
            result->limbs[i + j] = (uint32_t)(cur & 0xFFFFFFFFULL);
            /* Старшие 32 бита переносим дальше. */
            carry = cur >> 32;
        }

        /* Если после последнего j остался перенос - записываем его. */
        result->limbs[i + b->size] = (uint32_t)carry;
    }

    result->size = n;
    bu_normalize(result);

    return 0;
}

int bu_shl1(BigUInt *a)
{
    if (a->size == 0)
        return 0;

    if (bu_reserve(a, a->size + 1) != 0)
        return 1;

    uint32_t carry = 0;

    for (size_t i = 0; i < a->size; ++i) {
        uint32_t next_carry = a->limbs[i] >> 31;   /* старший бит */
        a->limbs[i] = (a->limbs[i] << 1) | carry;
        carry = next_carry;
    }

    if (carry != 0) {
        a->limbs[a->size] = carry;
        ++a->size;
    }

    return 0;
}

void bu_print_hex(const BigUInt *a)
{
    if (a->size == 0) {
        printf("0");
        return;
    }

    /* Старший блок печатаем без ведущих нулей. */
    printf("%x", a->limbs[a->size - 1]);

    /* Остальные блоки - ровно по 8 шестнадцатеричных цифр. */
    for (size_t i = a->size - 1; i > 0; --i)
        printf("%08x", a->limbs[i - 1]);
}

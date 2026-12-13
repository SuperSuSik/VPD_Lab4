/*
 * llm/model_1.c
 *
 * Пример ответа LLM №1 на задание из prompt.md.
 * Код написан как самостоятельная программа с тестами.
 *
 * Проверка: сложение BigUInt (little-endian, uint32_t limbs, size/capacity).
 *
 * Сборка:
 *   gcc -std=c11 -Wall -Wextra -Wpedantic llm/model_1.c -o build/model_1
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint32_t *limbs;
    size_t size;
    size_t capacity;
} BigUInt;

static int bu_reserve(BigUInt *a, size_t capacity)
{
    if (a->capacity >= capacity)
        return 0;

    uint32_t *tmp = realloc(a->limbs, capacity * sizeof *tmp);
    if (tmp == NULL)
        return 1;

    a->limbs = tmp;
    a->capacity = capacity;
    return 0;
}

static void bu_normalize(BigUInt *a)
{
    while (a->size > 0 && a->limbs[a->size - 1] == 0)
        --a->size;
}

static int bu_from_u64(BigUInt *a, uint64_t value)
{
    if (value == 0) {
        a->size = 0;
        return 0;
    }

    size_t need = (value > 0xFFFFFFFFULL) ? 2 : 1;

    if (bu_reserve(a, need) != 0)
        return 1;

    a->limbs[0] = (uint32_t)value;

    if (need == 2)
        a->limbs[1] = (uint32_t)(value >> 32);

    a->size = need;
    return 0;
}

static int bu_add(BigUInt *result, const BigUInt *a, const BigUInt *b)
{
    size_t n = (a->size > b->size) ? a->size : b->size;

    /* +1 на возможный перенос в новый старший блок. */
    if (bu_reserve(result, n + 1) != 0)
        return 1;

    uint64_t carry = 0;

    for (size_t i = 0; i < n; ++i) {
        uint64_t sum = carry;

        if (i < a->size)
            sum += a->limbs[i];

        if (i < b->size)
            sum += b->limbs[i];

        result->limbs[i] = (uint32_t)sum;
        carry = sum >> 32;
    }

    result->limbs[n] = (uint32_t)carry;
    result->size = n + 1;
    bu_normalize(result);

    return 0;
}

/* ---------- Тесты ---------- */

static void to_hex(const BigUInt *a, char *out, size_t out_size)
{
    if (a->size == 0) {
        snprintf(out, out_size, "0");
        return;
    }

    size_t pos = (size_t)snprintf(out, out_size, "%x", a->limbs[a->size - 1]);

    for (size_t i = a->size - 1; i > 0; --i)
        pos += (size_t)snprintf(out + pos, out_size - pos,
                                "%08x", a->limbs[i - 1]);
}

static void check(const char *name, BigUInt *value, const char *expected)
{
    char buffer[256];
    to_hex(value, buffer, sizeof buffer);

    printf("%-40s %s (got %s)\n",
           name, strcmp(buffer, expected) == 0 ? "PASS" : "FAIL", buffer);
}

static void test_add(const char *name, uint64_t x, uint64_t y,
                     const char *expected)
{
    BigUInt a = {NULL, 0, 0};
    BigUInt b = {NULL, 0, 0};
    BigUInt r = {NULL, 0, 0};

    if (bu_from_u64(&a, x) != 0 || bu_from_u64(&b, y) != 0 ||
        bu_add(&r, &a, &b) != 0) {
        printf("%-40s FAIL (allocation)\n", name);
    }
    else {
        check(name, &r, expected);
    }

    free(a.limbs);
    free(b.limbs);
    free(r.limbs);
}

int main(void)
{
    test_add("0 + 0", 0, 0, "0");
    test_add("1 + 1", 1, 1, "2");
    test_add("0xFFFFFFFF + 1", 0xFFFFFFFFULL, 1, "100000000");
    test_add("0xFFFFFFFFFFFFFFFF + 1",
             0xFFFFFFFFFFFFFFFFULL, 1, "10000000000000000");
    test_add("different sizes", 0x100000000ULL, 1, "100000001");
    test_add("zero + 0xFFFFFFFF", 0, 0xFFFFFFFFULL, "ffffffff");
    test_add("carry grows capacity", 0xFFFFFFFFFFFFFFFFULL,
             0xFFFFFFFFFFFFFFFFULL, "1fffffffffffffffe");

    return 0;
}

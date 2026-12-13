/*
 * llm/model_2.c
 *
 * Пример ответа LLM №2 на задание из prompt.md.
 * Этот ответ выглядит правдоподобно, но содержит типичные ошибки:
 *
 *   ОШИБКА 1: результат выделяется ровно на max(size) блоков,
 *             поэтому перенос в новый старший блок теряется.
 *   ОШИБКА 2: realloc() присваивается прямо в поле структуры,
 *             поэтому при неудаче старый указатель теряется.
 *   ОШИБКА 3: при ошибке выделения памяти return 1 без всякой диагностики.
 *
 * Задача лабораторной - найти такие ошибки тестами.
 *
 * Сборка:
 *   gcc -std=c11 -Wall -Wextra -Wpedantic llm/model_2.c -o build/model_2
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

static int bu_from_u64(BigUInt *a, uint64_t value)
{
    if (value == 0) {
        a->size = 0;
        return 0;
    }

    size_t need = (value > 0xFFFFFFFFULL) ? 2 : 1;

    if (a->capacity < need) {
        /* ОШИБКА 2: прямое присваивание результата realloc(). */
        a->limbs = realloc(a->limbs, need * sizeof *a->limbs);
        if (a->limbs == NULL)
            return 1;
        a->capacity = need;
    }

    a->limbs[0] = (uint32_t)value;
    if (need == 2)
        a->limbs[1] = (uint32_t)(value >> 32);
    a->size = need;
    return 0;
}

static int bu_add(BigUInt *result, const BigUInt *a, const BigUInt *b)
{
    size_t n = (a->size > b->size) ? a->size : b->size;

    /* ОШИБКА 1: здесь нет "+ 1" для возможного переноса. */
    if (result->capacity < n) {
        result->limbs = realloc(result->limbs, n * sizeof *result->limbs);
        if (result->limbs == NULL)
            return 1;   /* ОШИБКА 3: ошибка не обработана нормально */
        result->capacity = n;
    }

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

    /* ОШИБКА 1: carry после последнего блока просто теряется. */

    result->size = n;
    while (result->size > 0 && result->limbs[result->size - 1] == 0)
        --result->size;

    return 0;
}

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

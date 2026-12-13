/*
 * Проверка BigUInt и обязательные проверочные значения:
 *   2^304, 2^4096, 2^16384 в шестнадцатеричном виде.
 *
 * Также здесь есть тесты из пункта 13 методички.
 */

#include "bigint.h"

#include <stdio.h>
#include <string.h>

/* Превращаем BigUInt в строку с шестнадцатеричными цифрами. */
static void hex_to_string(const BigUInt *a, char *out, size_t out_size)
{
    if (a->size == 0) {
        snprintf(out, out_size, "0");
        return;
    }

    size_t pos = (size_t)snprintf(out, out_size, "%x", a->limbs[a->size - 1]);

    for (size_t i = a->size - 1; i > 0; --i) {
        pos += (size_t)snprintf(out + pos, out_size - pos,
                                "%08x", a->limbs[i - 1]);
    }
}

static int check_hex(const char *name, const BigUInt *value,
                     const char *expected)
{
    char buffer[5000];
    hex_to_string(value, buffer, sizeof buffer);

    int ok = (strcmp(buffer, expected) == 0);

    printf("%-42s %s\n", name, ok ? "OK" : "FAIL");
    printf("    got:      %s\n", buffer);
    printf("    expected: %s\n", expected);

    return ok ? 0 : 1;
}

static int test_add_u64(const char *name, uint64_t x, uint64_t y,
                        const char *expected)
{
    BigUInt a, b, r;
    bu_init(&a);
    bu_init(&b);
    bu_init(&r);

    int failed = 0;

    if (bu_from_u64(&a, x) != 0 ||
        bu_from_u64(&b, y) != 0 ||
        bu_add(&r, &a, &b) != 0) {
        printf("%-42s FAIL (allocation)\n", name);
        failed = 1;
    }
    else {
        failed = check_hex(name, &r, expected);
    }

    bu_free(&a);
    bu_free(&b);
    bu_free(&r);
    return failed;
}

static int test_mul_u64(const char *name, uint64_t x, uint64_t y,
                        const char *expected)
{
    BigUInt a, b, r;
    bu_init(&a);
    bu_init(&b);
    bu_init(&r);

    int failed = 0;

    if (bu_from_u64(&a, x) != 0 ||
        bu_from_u64(&b, y) != 0 ||
        bu_mul(&r, &a, &b) != 0) {
        printf("%-42s FAIL (allocation)\n", name);
        failed = 1;
    }
    else {
        failed = check_hex(name, &r, expected);
    }

    bu_free(&a);
    bu_free(&b);
    bu_free(&r);
    return failed;
}

/* a = 1; bits раз умножаем на 2 -> 2^bits. */
static int print_power(int bits)
{
    BigUInt a;
    bu_init(&a);

    if (bu_from_u64(&a, 1) != 0) {
        bu_free(&a);
        return 1;
    }

    for (int i = 0; i < bits; ++i) {
        if (bu_shl1(&a) != 0) {
            printf("2^%d: allocation failed\n", bits);
            bu_free(&a);
            return 1;
        }
    }

    printf("2^%-6d = 0x", bits);
    bu_print_hex(&a);
    printf("\n");

    bu_free(&a);
    return 0;
}

int main(void)
{
    int failed = 0;

    printf("=== BigUInt tests ===\n");

    failed += test_add_u64("0 + 0", 0, 0, "0");
    failed += test_add_u64("1 + 1", 1, 1, "2");
    failed += test_add_u64("0xFFFFFFFF + 1", 0xFFFFFFFFULL, 1, "100000000");
    failed += test_add_u64("0xFFFFFFFFFFFFFFFF + 1",
                           0xFFFFFFFFFFFFFFFFULL, 1, "10000000000000000");
    failed += test_add_u64("0x100000000 + 1 (different sizes)",
                           0x100000000ULL, 1, "100000001");
    failed += test_add_u64("0 + 0xFFFFFFFF", 0, 0xFFFFFFFFULL, "ffffffff");

    /* ---------- Сложение после роста capacity ---------- */

    {
        BigUInt a, tmp;
        bu_init(&a);
        bu_init(&tmp);

        bu_from_u64(&a, 1);

        int ok = 1;

        /* 40 раз прибавляем число к самому себе: 1 -> 2 -> 4 -> ... -> 2^40. */
        for (int i = 0; i < 40; ++i) {
            if (bu_add(&tmp, &a, &a) != 0) {
                ok = 0;
                break;
            }

            bu_free(&a);
            a = tmp;          /* tmp становится текущим числом */
            bu_init(&tmp);    /* tmp больше не владеет этой памятью */
        }

        if (ok)
            failed += check_hex("capacity growth: doubling 40 times", &a,
                                "10000000000");
        else {
            printf("capacity growth test: FAIL (allocation)\n");
            failed++;
        }

        bu_free(&a);
        bu_free(&tmp);
    }

    /* ---------- Вычитание ---------- */

    {
        BigUInt a, b, r;
        bu_init(&a);
        bu_init(&b);
        bu_init(&r);

        bu_from_u64(&a, 0x100000000ULL);
        bu_from_u64(&b, 1);

        if (bu_sub(&r, &a, &b) == 0)
            failed += check_hex("0x100000000 - 1", &r, "ffffffff");
        else {
            printf("%-42s FAIL\n", "0x100000000 - 1");
            failed++;
        }

        bu_free(&a);
        bu_free(&b);
        bu_free(&r);
    }

    {
        BigUInt a, b, r;
        bu_init(&a);
        bu_init(&b);
        bu_init(&r);

        bu_from_u64(&a, 123456789);
        bu_from_u64(&b, 123456789);

        if (bu_sub(&r, &a, &b) == 0)
            failed += check_hex("123456789 - 123456789", &r, "0");
        else {
            printf("%-42s FAIL\n", "123456789 - 123456789");
            failed++;
        }

        bu_free(&a);
        bu_free(&b);
        bu_free(&r);
    }

    /* ---------- Умножение ---------- */

    failed += test_mul_u64("0xFFFFFFFF * 0xFFFFFFFF",
                           0xFFFFFFFFULL, 0xFFFFFFFFULL,
                           "fffffffe00000001");
    failed += test_mul_u64("0x123456789 * 0x100000000",
                           0x123456789ULL, 0x100000000ULL,
                           "12345678900000000");

    printf("\n=== Powers of two ===\n");

    failed += print_power(304);
    failed += print_power(4096);
    failed += print_power(16384);

    printf("\n=== Result: %s ===\n", failed == 0 ? "ALL TESTS PASSED"
                                                  : "SOME TESTS FAILED");
    return failed == 0 ? 0 : 1;
}

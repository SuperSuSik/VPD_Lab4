/*
 * Дополнительное задание: факториал большого n.
 * Использует BigUInt из bigint.c / bigint.h.
 *
 * Запуск:
 *   ./factorial        -> 100!
 *   ./factorial 50     -> 50!
 *
 * Печатает результат в десятичном виде: для этого делим число
 * на 10 и собираем остатки (обычное деление "в столбик").
 */

#include "bigint.h"

#include <stdio.h>
#include <stdlib.h>

/* Печать BigUInt в десятичной системе. */
static void print_decimal(const BigUInt *value)
{
    BigUInt temp;
    bu_init(&temp);

    if (bu_copy(&temp, value) != 0) {
        fprintf(stderr, "Allocation failed\n");
        return;
    }

    if (temp.size == 0) {
        printf("0\n");
        bu_free(&temp);
        return;
    }

    char digits[10000];   /* хватает примерно до 2000! */
    size_t count = 0;

    while (temp.size > 0 && count < sizeof digits) {
        uint64_t remainder = 0;

        /* Делим число на 10, начиная со старшего блока. */
        for (size_t i = temp.size; i > 0; --i) {
            uint64_t cur = (remainder << 32) | temp.limbs[i - 1];
            temp.limbs[i - 1] = (uint32_t)(cur / 10);
            remainder = cur % 10;
        }

        bu_normalize(&temp);
        digits[count] = (char)('0' + (int)remainder);
        ++count;
    }

    /* Остатки шли с конца, поэтому печатаем в обратном порядке. */
    while (count > 0) {
        --count;
        putchar(digits[count]);
    }
    putchar('\n');

    bu_free(&temp);
}

int main(int argc, char **argv)
{
    int n = 100;

    if (argc > 1)
        n = atoi(argv[1]);

    if (n < 0 || n > 2000) {
        fprintf(stderr, "Usage: %s [n], where 0 <= n <= 2000\n", argv[0]);
        return 1;
    }

    BigUInt result;
    bu_init(&result);

    if (bu_from_u64(&result, 1) != 0) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    for (int i = 2; i <= n; ++i) {
        BigUInt factor;
        BigUInt next;

        bu_init(&factor);
        bu_init(&next);

        if (bu_from_u64(&factor, (uint64_t)i) != 0 ||
            bu_mul(&next, &result, &factor) != 0) {
            fprintf(stderr, "Allocation failed\n");
            bu_free(&factor);
            bu_free(&next);
            bu_free(&result);
            return 1;
        }

        bu_free(&result);
        result = next;   /* next становится новым результатом */
        bu_free(&factor);
    }

    printf("%d! = ", n);
    print_decimal(&result);

    bu_free(&result);
    return 0;
}

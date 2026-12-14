/*
 * Проверка двусвязного числа.
 */

#include "digit.h"

#include <stdio.h>

int main(void)
{
    struct BigNumber number;
    bn_init(&number);

    if (bn_from_string(&number, "12345678901234567890") != 0) {
        fprintf(stderr, "Bad number\n");
        return 1;
    }

    printf("forward:  ");
    bn_print_forward(&number);
    printf("\n");

    printf("backward: ");
    bn_print_backward(&number);
    printf("\n");

    printf("size = %zu\n", number.size);

    /* Добавляем цифры в начало и в конец. */
    bn_push_front(&number, 9);
    bn_push_back(&number, 7);

    printf("\nafter push 9 to front and 7 to back:\n");
    printf("forward:  ");
    bn_print_forward(&number);
    printf("\n");

    /*
     * Стоимость одного узла: цифра 1 байт + два указателя + выравнивание.
     * На 64-битной системе обычно 24 байта на одну десятичную цифру.
     */
    printf("\nsizeof(Digit) = %zu bytes per digit\n", sizeof(Digit));

    bn_free(&number);

    printf("after free: head = %s, size = %zu\n",
           (number.head == NULL) ? "NULL" : "not NULL",
           number.size);

    return 0;
}

/*
 * Проверка двусвязного числа.
 * Здесь мы создаём число, печатаем его в обе стороны,
 * добавляем цифры и освобождаем память.
 */

#include "digit.h"

#include <stdio.h>

int main(void)
{
    /* Создаём пустое число. */
    struct BigNumber number;
    bn_init(&number);

    /* Заполняем число из строки. */
    if (bn_from_string(&number, "12345678901234567890") != 0) {
        fprintf(stderr, "Bad number\n");
        return 1;
    }

    /* Печать слева направо: от head к tail. */
    printf("forward:  ");
    bn_print_forward(&number);
    printf("\n");

    /* Печать справа налево: от tail к head. */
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
     * Это дорого по памяти и плохо для кэша.
     */
    printf("\nsizeof(Digit) = %zu bytes per digit\n", sizeof(Digit));

    /* Освобождаем все узлы списка. */
    bn_free(&number);

    /* Проверяем, что после free список пуст. */
    printf("after free: head = %s, size = %zu\n",
           (number.head == NULL) ? "NULL" : "not NULL",
           number.size);

    return 0;
}

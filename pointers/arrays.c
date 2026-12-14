/*
 * Часть I. Массив и указатель.
 * Пункты 3.3 и 3.4 методички.
 *
 * Главная мысль:
 *   массив - это не указатель;
 *   но в выражениях имя массива превращается в адрес его первого элемента.
 *   Поэтому a[i] и *(a + i) означают одно и то же.
 */

#include <stdio.h>

int main(void)
{
    int a[5] = {10, 20, 30, 40, 50};

    /* sizeof(a) - размер ВСЕГО массива: 5 * 4 = 20 байт.
       sizeof(&a[0]) - размер указателя: 8 байт на 64-битной системе. */
    printf("sizeof(a)     = %zu\n", sizeof(a));
    printf("sizeof(&a[0]) = %zu\n", sizeof(&a[0]));
    printf("sizeof(int)   = %zu\n", sizeof(int));

    printf("\n-- a[i] and *(a + i) --\n");
    for (size_t i = 0; i < 5; ++i) {
        printf("a[%zu] = %d, *(a + %zu) = %d\n",
               i, a[i], i, *(a + i));
    }

    printf("\n-- pointer arithmetic --\n");
    for (int *p = a; p < a + 5; ++p) {
        printf("address = %p, value = %d\n", (void *)p, *p);
    }

    /* p + 1 переходит к СЛЕДУЮЩЕМУ int, то есть на 4 байта вперёд,
       а не на 1 байт. Проверим это в байтах.
       Приводим к char*, потому что sizeof(char) == 1 байт. */
    long distance = (long)((char *)&a[1] - (char *)&a[0]);
    printf("\n&a[1] - &a[0] in bytes = %ld\n", distance);

    return 0;
}

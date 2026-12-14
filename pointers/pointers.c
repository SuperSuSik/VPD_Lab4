/*
 * Часть I. Указатели и адреса.
 * Пункты 3.1 и 3.2 методички.
 *
 * Что показывает программа:
 *   1) значение переменной;
 *   2) адрес переменной;
 *   3) указатель хранит этот адрес;
 *   4) *ptr (разыменование) даёт доступ к значению по адресу;
 *   5) у указателя есть свой собственный адрес;
 *   6) размер указателя не зависит от типа, на который он указывает.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* ---------- 3.1. Значение, адрес, указатель, разыменование ---------- */

    int value = 304;
    int *ptr = &value;  /* ptr = адрес переменной value */

    printf("value  = %d\n", value);

    /* %p печатает адрес. (void *) нужен, чтобы printf не ругался.
       &value - адрес переменной value.
       ptr    - значение указателя (там лежит тот же адрес).
       *ptr   - значение по адресу (разыменование). */
    printf("&value = %p\n", (void *)&value);
    printf("ptr    = %p\n", (void *)ptr);
    printf("*ptr   = %d\n", *ptr);

    /* Пишем новое значение ПО АДРЕСУ. Поэтому меняется сама value. */
    *ptr = 305;
    printf("value after *ptr = 305: %d\n", value);

    /* Указатель - это тоже объект в памяти, у него есть свой адрес. */
    printf("&ptr   = %p\n", (void *)&ptr);
    printf("sizeof(ptr) = %zu\n", sizeof(ptr));

    /* ---------- 3.2. Размеры указателей разных типов ---------- */

    char   *pc = NULL;
    int    *pi = NULL;
    double *pd = NULL;
    void   *pv = NULL;

    printf("\nSizes of pointers on this computer:\n");
    printf("char*   = %zu\n", sizeof(pc));
    printf("int*    = %zu\n", sizeof(pi));
    printf("double* = %zu\n", sizeof(pd));
    printf("void*   = %zu\n", sizeof(pv));

    /*
     * На обычной 64-битной системе все указатели занимают 8 байт.
     * Но стандарт C НЕ требует одинакового размера: это свойство платформы.
     */

    return 0;
}

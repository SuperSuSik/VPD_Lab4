/*
 * Часть II. Динамическая память в C.
 * Пункты 4.2, 4.3, 4.4 методички.
 *
 * Что делает программа:
 *   1) создаёт динамический массив через malloc();
 *   2) при заполнении увеличивает ёмкость В ДВА РАЗА через realloc();
 *   3) освобождает память через free();
 *   4) показывает, что calloc() заполняет память нулями.
 *
 * Ввод: целые числа. Ноль (0) завершает ввод.
 */

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    /* size - сколько элементов уже записано в массив.
       capacity - сколько элементов может поместиться сейчас. */
    size_t size = 0;
    size_t capacity = 1;

    /* malloc выделяет память "в куче" (heap).
       sizeof *data = размер одного элемента (int).
       Так можно не повторять тип вручную. */
    int *data = malloc(capacity * sizeof *data);

    /* Всегда проверяем, удалось ли выделить память. */
    if (data == NULL) {
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }

    printf("Enter integers, 0 to finish:\n");

    for (;;) {
        int x;

        /* scanf возвращает 1, если число успешно прочитано. */
        if (scanf("%d", &x) != 1)
            break;

        /* 0 - условие завершения ввода. */
        if (x == 0)
            break;

        /* Если свободного места нет - расширяем массив в два раза. */
        if (size == capacity) {
            size_t new_capacity = capacity * 2;

            /*
             * ВАЖНО: результат realloc() сохраняем в tmp.
             * Если сразу написать data = realloc(data, ...) и realloc
             * вернёт NULL, старый адрес потеряется - это утечка памяти.
             */
            int *tmp = realloc(data, new_capacity * sizeof *data);

            if (tmp == NULL) {
                fprintf(stderr, "realloc failed\n");
                free(data);      /* старый блок ещё жив, его надо освободить */
                return 1;
            }

            /* Теперь безопасно заменить старый указатель на новый. */
            data = tmp;
            capacity = new_capacity;

            printf("  capacity increased to %zu\n", capacity);
        }

        /* Записываем число в массив и увеличиваем количество элементов. */
        data[size] = x;
        ++size;
    }

    printf("\nYou entered:");
    for (size_t i = 0; i < size; ++i)
        printf(" %d", data[i]);

    printf("\nsize = %zu, capacity = %zu\n", size, capacity);

    /* Освобождаем память, когда она больше не нужна. */
    free(data);
    data = NULL;   /* защитная мера: больше не используем старый адрес */

    /* ---------- malloc() vs calloc() ---------- */

    size_t n = 5;

    /* calloc выделяет память и заполняет её нулевыми байтами. */
    int *zeros = calloc(n, sizeof *zeros);

    if (zeros == NULL) {
        fprintf(stderr, "calloc failed\n");
        return 1;
    }

    /*
     * calloc() гарантирует нулевые БАЙТЫ. Для int на обычной платформе
     * это даёт нули. Читать память после malloc() без инициализации нельзя.
     */
    printf("\ncalloc array:");
    for (size_t i = 0; i < n; ++i)
        printf(" %d", zeros[i]);
    printf("\n");

    free(zeros);
    zeros = NULL;

    return 0;
}

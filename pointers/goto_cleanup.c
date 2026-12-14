/*
 * Пункт 4.6 методички: goto cleanup - одна точка освобождения ресурсов.
 *
 * Сначала создаём файл example.txt, чтобы первый вызов работал.
 * Второй вызов пытается открыть несуществующий файл и корректно
 * завершается через cleanup.
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * Возвращает 0 при успехе и 1 при ошибке.
 * Все ресурсы освобождаются в одном месте - после метки cleanup.
 */
int process(const char *name)
{
    int result = 1;          /* по умолчанию считаем, что была ошибка */
    FILE *file = NULL;       /* пока файл не открыт */
    int *data = NULL;        /* пока память не выделена */

    /* Пытаемся открыть файл. */
    file = fopen(name, "r");
    if (file == NULL)
        goto cleanup;        /* если не получилось - идём к очистке */

    /* Пытаемся выделить память. */
    data = malloc(304 * sizeof *data);
    if (data == NULL)
        goto cleanup;        /* если не получилось - идём к очистке */

    /* Полезная работа: просто читаем первый символ. */
    int ch = fgetc(file);
    printf("file '%s': first character = '%c'\n", name, ch);

    /* Если дошли сюда, ошибок не было. */
    result = 0;

cleanup:
    /* Освобождаем память. free(NULL) безопасен. */
    free(data);

    /* Закрываем файл только если он реально был открыт. */
    if (file != NULL)
        fclose(file);

    return result;
}

int main(void)
{
    /* Создаём файл для первого вызова. */
    FILE *file = fopen("example.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "cannot create example.txt\n");
        return 1;
    }
    fputs("Hello from VPD Lab 04\n", file);
    fclose(file);

    /* Первый вызов успешный, второй - с ошибкой (файла нет). */
    printf("process(\"example.txt\")  = %d\n", process("example.txt"));
    printf("process(\"missing.txt\")  = %d\n", process("missing.txt"));

    return 0;
}

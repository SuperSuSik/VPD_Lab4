/*
 * Часть V. Текстовые файлы.
 * Пункт 7.2 методички.
 *
 * 1) записываем числа в numbers.txt;
 * 2) закрываем файл;
 * 3) снова открываем и читаем строки через fgets.
 */

#include <stdio.h>

int main(void)
{
    const char *name = "numbers.txt";

    /* ---------- Запись ---------- */

    FILE *file = fopen(name, "w");   /* "w" создаёт или очищает файл */

    if (file == NULL) {
        fprintf(stderr, "Cannot open %s for writing\n", name);
        return 1;
    }

    for (int i = 0; i < 5; ++i)
        fprintf(file, "%d\n", i * i);

    fclose(file);   /* обязательно закрыть, чтобы данные точно попали в файл */

    /* ---------- Чтение ---------- */

    file = fopen(name, "r");

    if (file == NULL) {
        fprintf(stderr, "Cannot open %s for reading\n", name);
        return 1;
    }

    char line[128];

    printf("Contents of %s:\n", name);

    while (fgets(line, sizeof line, file) != NULL)
        fputs(line, stdout);

    fclose(file);

    return 0;
}

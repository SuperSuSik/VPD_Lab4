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

    /* fopen открывает файл. Режим "w" - запись в текстовый файл:
       если файла нет, он создаётся; если есть - очищается. */
    FILE *file = fopen(name, "w");

    /* Если открыть файл не получилось, fopen вернёт NULL. */
    if (file == NULL) {
        fprintf(stderr, "Cannot open %s for writing\n", name);
        return 1;
    }

    /* fprintf пишет в файл почти так же, как printf печатает на экран. */
    for (int i = 0; i < 5; ++i)
        fprintf(file, "%d\n", i * i);

    /* Обязательно закрываем файл, чтобы данные точно попали на диск. */
    fclose(file);

    /* ---------- Чтение ---------- */

    /* Открываем тот же файл снова, но уже для чтения ("r"). */
    file = fopen(name, "r");

    if (file == NULL) {
        fprintf(stderr, "Cannot open %s for reading\n", name);
        return 1;
    }

    /* Буфер для одной строки. */
    char line[128];

    printf("Contents of %s:\n", name);

    /* fgets читает строку из файла.
       Когда строки закончились, fgets возвращает NULL. */
    while (fgets(line, sizeof line, file) != NULL)
        fputs(line, stdout);  /* печатаем строку на экран */

    /* Закрываем файл после чтения. */
    fclose(file);

    return 0;
}

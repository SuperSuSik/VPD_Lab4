/*
 * Часть V. Главная ловушка: указатель внутри структуры.
 * Пункт 7.5 методички.
 *
 * Если в структуре есть char *name, то fwrite() запишет в файл
 * ЧИСЛО (адрес в памяти), а не символы строки.
 *
 * Как показывать:
 *   ./pointer_trap          - записать "плохой" файл и показать размеры
 *   ./pointer_trap read     - прочитать файл в НОВОМ запуске программы
 *
 * Во втором запуске адрес из файла уже не совпадает с адресом
 * настоящей строки. Мы НЕ разыменовываем прочитанный указатель -
 * это было бы ошибкой (use-after-free / неверный адрес).
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Структура с УКАЗАТЕЛЕМ внутри.
 * name хранит адрес строки, а не сами символы. */
typedef struct {
    uint32_t id;
    char *name;       /* указатель! */
} Student;

/* ---------- Плохой вариант: пишем структуру целиком ---------- */

static void write_bad(void)
{
    // Создаём структуру.
    Student s;
    s.id = 1;

    // Выделяем память под строку и копируем туда текст.
    s.name = malloc(12);
    if (s.name == NULL)
        return;

    strcpy(s.name, "Ivan Ivanov");

    // Печатаем адрес, где реально лежит строка.
    printf("string is at address %p\n", (void *)s.name);

    // Открываем бинарный файл для записи.
    FILE *file = fopen("student_bad.dat", "wb");
    if (file == NULL) {
        free(s.name);
        return;
    }

    // fwrite записывает байты структуры как есть.
    // Вместе с id в файл попадёт значение указателя name (адрес).
    // Сами символы "Ivan Ivanov" в файл НЕ попадут.
    fwrite(&s, sizeof s, 1, file);
    fclose(file);

    // Показываем, почему размер файла не совпадает с длиной текста.
    printf("sizeof(Student) = %zu bytes\n", sizeof(Student));
    printf("text needs %zu bytes (with '\\0')\n", strlen(s.name) + 1);

    // Узнаём реальный размер файла.
    file = fopen("student_bad.dat", "rb");
    if (file != NULL) {
        // fseek/ftell - простой способ узнать размер файла.
        fseek(file, 0, SEEK_END);
        long size = ftell(file);
        fclose(file);
        printf("student_bad.dat size = %ld bytes\n", size);
    }

    // Освобождаем память строки.
    free(s.name);
}

/* ---------- Чтение "плохого" файла в новом запуске ---------- */

static void read_bad(void)
{
    Student loaded;

    // Открываем файл, который записали раньше.
    FILE *file = fopen("student_bad.dat", "rb");
    if (file == NULL) {
        fprintf(stderr, "Run './pointer_trap' first\n");
        return;
    }

    // Читаем структуру обратно.
    // В loaded.name попадёт СТАРЫЙ адрес из прошлого запуска.
    fread(&loaded, sizeof loaded, 1, file);
    fclose(file);

    // Создаём новую строку в этом запуске, чтобы сравнить адреса.
    char *current = malloc(16);
    if (current == NULL)
        return;
    strcpy(current, "New String");

    // Печатаем адреса. Они могут совпасть случайно, но обычно разные.
    printf("address stored in file:          %p\n", (void *)loaded.name);
    printf("address of a string in this run: %p\n", (void *)current);
    printf("same? %s\n", (loaded.name == current) ? "yes" : "no");

    printf("\nThe file contains an address, not the text.\n");
    printf("After a restart the old address is meaningless.\n");

    // ВАЖНО: нельзя делать printf("%s", loaded.name)
    // и нельзя делать free(loaded.name).
    // Этот адрес из файла - чужой/старый.

    free(current);
}

/* ---------- Правильный вариант: сохраняем символы ---------- */

static void correct_demo(void)
{
    // Данные, которые хотим сохранить.
    const char *name = "Ivan Ivanov";
    uint32_t id = 1;

    // Длина строки + 1 байт на символ конца строки '\0'.
    uint32_t length = (uint32_t)strlen(name) + 1;

    // Открываем файл для бинарной записи.
    FILE *file = fopen("student_good.dat", "wb");
    if (file == NULL)
        return;

    // Сохраняем поля по отдельности:
    // 1) id
    // 2) длину строки
    // 3) сами символы строки
    fwrite(&id, sizeof id, 1, file);
    fwrite(&length, sizeof length, 1, file);
    fwrite(name, 1, length, file);   /* сохраняем САМИ СИМВОЛЫ */

    fclose(file);

    /* Чтение правильного формата. */
    file = fopen("student_good.dat", "rb");
    if (file == NULL)
        return;

    uint32_t id2;
    uint32_t length2;
    char buffer[128];

    // Читаем в том же порядке, в каком записывали.
    fread(&id2, sizeof id2, 1, file);
    fread(&length2, sizeof length2, 1, file);

    // Защита: не читаем больше, чем помещается в buffer.
    if (length2 > sizeof buffer)
        length2 = sizeof buffer;

    fread(buffer, 1, length2, file);
    fclose(file);

    // На всякий случай ставим конец строки.
    buffer[sizeof buffer - 1] = '\0';

    printf("\ncorrect file: id = %u, name = %s\n", id2, buffer);
}

int main(int argc, char **argv)
{
    // Если передали аргумент "read" - читаем плохой файл.
    if (argc > 1 && strcmp(argv[1], "read") == 0) {
        read_bad();
        return 0;
    }

    // Иначе записываем плохой файл и показываем правильный вариант.
    write_bad();
    correct_demo();

    return 0;
}

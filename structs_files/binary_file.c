/*
 * Часть V. Бинарные файлы.
 * Пункты 7.3 и 7.4 методички.
 *
 * Сохраняем массив структур через fwrite(), затем читаем через fread().
 * В структуре НЕТ указателей - только массив char фиксированного размера,
 * поэтому такой снимок хотя бы работает в пределах одной программы.
 */

#include <stdint.h>
#include <stdio.h>

/* Структура студента.
 * typedef используется здесь потому, что так показано в методичке (7.3). */
typedef struct {
    uint32_t id;      /* номер студента */
    char name[64];    /* имя хранится прямо внутри структуры */
    uint32_t group_id;
} Student;

int main(void)
{
    /* Массив структур для записи в файл. */
    Student students[] = {
        {1, "Ivan Ivanov", 304},
        {2, "Anna Petrova", 304},
        {3, "Petr Smirnov", 305}
    };

    /* Считаем количество элементов в массиве. */
    size_t count = sizeof students / sizeof students[0];

    /* ---------- Запись ---------- */

    /* "wb" - открыть бинарный файл для записи. */
    FILE *file = fopen("students.dat", "wb");

    if (file == NULL) {
        fprintf(stderr, "Cannot open students.dat for writing\n");
        return 1;
    }

    /* fwrite записывает данные из памяти в файл.
       Аргументы: откуда, размер одного элемента, сколько элементов, файл. */
    size_t written = fwrite(students, sizeof students[0], count, file);

    /* Закрываем файл после записи. */
    fclose(file);

    printf("written = %zu\n", written);
    printf("sizeof(Student) = %zu, file size should be %zu\n",
           sizeof(Student), written * sizeof(Student));

    /* ---------- Чтение ---------- */

    /* Массив с запасом, куда будем читать данные из файла. */
    Student loaded[10];

    /* "rb" - открыть бинарный файл для чтения. */
    file = fopen("students.dat", "rb");

    if (file == NULL) {
        fprintf(stderr, "Cannot open students.dat for reading\n");
        return 1;
    }

    /* fread читает данные из файла в память.
       Возвращает количество реально прочитанных элементов. */
    size_t read_count = fread(loaded, sizeof loaded[0], 10, file);
    fclose(file);

    printf("\nread = %zu\n", read_count);

    /* Печатаем то, что прочитали. */
    for (size_t i = 0; i < read_count; ++i) {
        printf("%u %s %u\n",
               loaded[i].id,
               loaded[i].name,
               loaded[i].group_id);
    }

    return 0;
}

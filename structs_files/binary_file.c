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

typedef struct {
    uint32_t id;
    char name[64];
    uint32_t group_id;
} Student;

int main(void)
{
    Student students[] = {
        {1, "Ivan Ivanov", 304},
        {2, "Anna Petrova", 304},
        {3, "Petr Smirnov", 305}
    };

    size_t count = sizeof students / sizeof students[0];

    /* ---------- Запись ---------- */

    FILE *file = fopen("students.dat", "wb");   /* "wb" - бинарная запись */

    if (file == NULL) {
        fprintf(stderr, "Cannot open students.dat for writing\n");
        return 1;
    }

    size_t written = fwrite(students, sizeof students[0], count, file);
    fclose(file);

    printf("written = %zu\n", written);
    printf("sizeof(Student) = %zu, file size should be %zu\n",
           sizeof(Student), written * sizeof(Student));

    /* ---------- Чтение ---------- */

    Student loaded[10];   /* массив с запасом */

    file = fopen("students.dat", "rb");   /* "rb" - бинарное чтение */

    if (file == NULL) {
        fprintf(stderr, "Cannot open students.dat for reading\n");
        return 1;
    }

    size_t read_count = fread(loaded, sizeof loaded[0], 10, file);
    fclose(file);

    printf("\nread = %zu\n", read_count);

    for (size_t i = 0; i < read_count; ++i) {
        printf("%u %s %u\n",
               loaded[i].id,
               loaded[i].name,
               loaded[i].group_id);
    }

    return 0;
}

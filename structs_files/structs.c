/*
 * Часть IV. Структуры и пользовательские типы.
 * Пункты 6.1 - 6.4 методички.
 */

#include <stdio.h>
#include <stddef.h>   /* offsetof */

/* ---------- 1. Предварительное объявление (forward declaration) ---------- */
struct Person;

/* ---------- 2. Обычная именованная структура ---------- */
struct Person {
    char name[64];
    int age;
};

/* ---------- 3. Определение структуры + переменная сразу ---------- */
struct Animal {
    char name[32];
    int legs;
} dog = {"Bobik", 4};

/* ---------- 4. Анонимная структура + переменная ---------- */
struct {
    char name[32];
    int age;
} anonymous_person = {"Anon", 20};

/* ---------- 5. Анонимная структура + typedef ---------- */
typedef struct {
    char name[64];
    int age;
} PersonT;

/* ---------- 6. Именованная структура + typedef ---------- */
typedef struct Student {
    char name[64];
    int group;
} Student;

/* Структура для эксперимента с padding (заполнением). */
struct Example {
    char a;
    int b;
    char c;
};

int main(void)
{
    /* ---------- 6.2. Инициализация ---------- */

    struct Person tom = {"Tom", 38};

    /* Designated initializer: значения привязаны к именам полей. */
    struct Person bob = {
        .name = "Bob",
        .age = 41
    };

    PersonT anna = {"Anna", 19};
    Student student = {"Ivan Ivanov", 304};

    printf("tom: %s %d\n", tom.name, tom.age);
    printf("bob: %s %d\n", bob.name, bob.age);
    printf("anna: %s %d\n", anna.name, anna.age);
    printf("student: %s, group %d\n", student.name, student.group);
    printf("dog: %s, legs %d\n", dog.name, dog.legs);
    printf("anonymous: %s %d\n", anonymous_person.name, anonymous_person.age);

    /* ---------- 6.3. Операторы . и -> ---------- */

    struct Person *p = &tom;

    printf("\ntom.name = %s\n", tom.name);       /* объект: точка */
    printf("p->name  = %s\n", p->name);          /* указатель: стрелка */
    printf("(*p).name = %s\n", (*p).name);       /* p->x  это  (*p).x */

    /* ---------- 6.4. Padding и alignment ---------- */

    printf("\nsizeof(struct Example) = %zu\n", sizeof(struct Example));

    size_t sum = sizeof(char) + sizeof(int) + sizeof(char);
    printf("sum of field sizes     = %zu\n", sum);

    printf("offset of a = %zu\n", offsetof(struct Example, a));
    printf("offset of b = %zu\n", offsetof(struct Example, b));
    printf("offset of c = %zu\n", offsetof(struct Example, c));

    /*
     * Обычно получается 12, а не 6: компилятор вставляет пустые байты,
     * чтобы поле int b было выровнено по адресу, кратному 4.
     * Это и есть padding (заполнение).
     */

    return 0;
}

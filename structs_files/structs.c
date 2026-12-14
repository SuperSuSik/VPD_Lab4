/*
 * Часть IV. Структуры и пользовательские типы.
 * Пункты 6.1 - 6.4 методички.
 *
 * Здесь показываем:
 * - разные способы объявления struct;
 * - typedef;
 * - инициализацию;
 * - операторы . и ->;
 * - padding (заполнение) и alignment (выравнивание).
 */

#include <stdio.h>
#include <stddef.h>   /* offsetof - показывает смещение поля внутри структуры */

/* ---------- 1. Предварительное объявление (forward declaration) ---------- */
/* Говорим компилятору: "структура Person существует, определим позже". */
struct Person;

/* ---------- 2. Обычная именованная структура ---------- */
/* Это обычное определение структуры с именем Person. */
struct Person {
    char name[64];  // строка (массив символов) фиксированного размера
    int age;        // возраст
};

/* ---------- 3. Определение структуры + переменная сразу ---------- */
/* Можно сразу после } объявить переменную dog. */
struct Animal {
    char name[32];
    int legs;
} dog = {"Bobik", 4};

/* ---------- 4. Анонимная структура + переменная ---------- */
/* У структуры нет имени типа, но есть переменная anonymous_person. */
struct {
    char name[32];
    int age;
} anonymous_person = {"Anon", 20};

/* ---------- 5. Анонимная структура + typedef ---------- */
/* typedef даёт типу короткое имя PersonT.
   Это прямо показано в методичке. */
typedef struct {
    char name[64];
    int age;
} PersonT;

/* ---------- 6. Именованная структура + typedef ---------- */
/* Здесь есть и имя struct Student, и короткое имя Student. */
typedef struct Student {
    char name[64];
    int group;
} Student;

/* Структура для эксперимента с padding (заполнением). */
struct Example {
    char a;   // 1 байт
    int b;    // обычно 4 байта
    char c;   // 1 байт
};

int main(void)
{
    /* ---------- 6.2. Инициализация ---------- */

    // Обычная инициализация по порядку полей.
    struct Person tom = {"Tom", 38};

    // Designated initializer: указываем имя поля.
    // Это удобно, когда полей много.
    struct Person bob = {
        .name = "Bob",
        .age = 41
    };

    // PersonT - это typedef-имя, писать struct не нужно.
    PersonT anna = {"Anna", 19};

    // Student - тоже typedef-имя.
    Student student = {"Ivan Ivanov", 304};

    printf("tom: %s %d\n", tom.name, tom.age);
    printf("bob: %s %d\n", bob.name, bob.age);
    printf("anna: %s %d\n", anna.name, anna.age);
    printf("student: %s, group %d\n", student.name, student.group);
    printf("dog: %s, legs %d\n", dog.name, dog.legs);
    printf("anonymous: %s %d\n", anonymous_person.name, anonymous_person.age);

    /* ---------- 6.3. Операторы . и -> ---------- */

    // p хранит адрес структуры tom.
    struct Person *p = &tom;

    // Если у нас сама структура - используем точку.
    printf("\ntom.name = %s\n", tom.name);

    // Если у нас указатель на структуру - используем стрелку.
    printf("p->name  = %s\n", p->name);

    // Стрелка - это то же самое, что (*p).name.
    printf("(*p).name = %s\n", (*p).name);

    /* ---------- 6.4. Padding и alignment ---------- */

    // sizeof показывает реальный размер структуры в памяти.
    printf("\nsizeof(struct Example) = %zu\n", sizeof(struct Example));

    // Считаем "чистую" сумму размеров полей без padding.
    size_t sum = sizeof(char) + sizeof(int) + sizeof(char);
    printf("sum of field sizes     = %zu\n", sum);

    // offsetof показывает, с какого байта начинается каждое поле.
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

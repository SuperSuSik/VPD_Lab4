/*
 * Часть III. Динамическая память в C++.
 * Пункты 5.1 - 5.4 методички.
 *
 * Показывает:
 *   - new/delete для одного объекта;
 *   - new[]/delete[] для массива;
 *   - вызов конструктора и деструктора;
 *   - исключение std::bad_alloc;
 *   - форму new (std::nothrow), которая возвращает nullptr.
 */

#include <iostream>
#include <new>

struct Student {
    Student()
    {
        std::cout << "Student constructor\n";
    }

    ~Student()
    {
        std::cout << "Student destructor\n";
    }
};

int main()
{
    /* ---------- 5.1. new и delete ---------- */

    int *p = new int(304);          /* память + объект со значением 304 */
    std::cout << "*p = " << *p << '\n';
    delete p;
    p = nullptr;

    /* ---------- 5.2. new[] и delete[] ---------- */

    int *data = new int[5]{};       /* {} зануляет элементы */

    for (int i = 0; i < 5; ++i)
        data[i] = i * i;

    std::cout << "array:";
    for (int i = 0; i < 5; ++i)
        std::cout << ' ' << data[i];
    std::cout << '\n';

    delete[] data;                  /* для массива обязательно delete[] */
    data = nullptr;

    /* ---------- 5.3. Конструктор и деструктор ---------- */

    std::cout << "\nnew Student:\n";
    Student *student = new Student;
    delete student;                 /* здесь вызывается деструктор */

    /* ---------- 5.4. Ошибка выделения памяти ---------- */

    std::cout << "\nTrying a huge allocation:\n";

    try {
        /* Заведомо слишком большой размер.
           Размер храним в переменной, иначе компилятор может
           отклонить массив ещё на этапе компиляции. */
        size_t huge_count = 1000000000000000000ULL;
        int *huge = new int[huge_count];
        delete[] huge;              /* сюда управление обычно не дойдёт */
    }
    catch (const std::bad_alloc& error) {
        std::cout << "bad_alloc: " << error.what() << '\n';
    }

    std::cout << "\nTrying new (std::nothrow):\n";

    size_t huge_count = 1000000000000000000ULL;
    int *other = new (std::nothrow) int[huge_count];

    if (other == nullptr) {
        std::cerr << "Allocation failed\n";
    }
    else {
        std::cout << "Allocation OK\n";
        delete[] other;
    }

    return 0;
}

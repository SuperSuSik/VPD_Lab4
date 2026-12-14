/*
 * Часть III. Динамическая память в C++.
 * Пункты 5.1 - 5.4 методички.
 *
 * Показывает:
 *   - new/delete для одного объекта;
 *   - new[]/delete[] для массива;
 *   - вызов конструктора и деструктора;
 *   - исключение bad_alloc;
 *   - форму new (nothrow), которая возвращает nullptr.
 */

#include <iostream>
#include <new>

using namespace std;  // чтобы не писать std:: перед cout, cin, bad_alloc и т.д.

// Простая структура со своим конструктором и деструктором.
// Конструктор вызывается при создании объекта.
// Деструктор вызывается при уничтожении объекта.
struct Student {
    Student()
    {
        cout << "Student constructor\n";
    }

    ~Student()
    {
        cout << "Student destructor\n";
    }
};

int main()
{
    /* ---------- 5.1. new и delete ---------- */

    // new создаёт один объект типа int в динамической памяти.
    // В скобках (304) задаём начальное значение.
    int *p = new int(304);
    cout << "*p = " << *p << '\n';

    // delete освобождает память, выделенную через new.
    delete p;

    // После delete указатель лучше занулить, чтобы случайно не использовать.
    p = nullptr;

    /* ---------- 5.2. new[] и delete[] ---------- */

    // new int[5]{} создаёт массив из 5 int.
    // Пустые фигурные скобки {} заполняют массив нулями.
    int *data = new int[5]{};

    // Заполняем массив квадратами чисел.
    for (int i = 0; i < 5; ++i)
        data[i] = i * i;

    cout << "array:";
    for (int i = 0; i < 5; ++i)
        cout << ' ' << data[i];
    cout << '\n';

    // Для массива нужен delete[], а не delete.
    delete[] data;
    data = nullptr;

    /* ---------- 5.3. Конструктор и деструктор ---------- */

    cout << "\nnew Student:\n";

    // new для пользовательского типа вызывает конструктор.
    Student *student = new Student;

    // delete вызывает деструктор.
    delete student;

    /* ---------- 5.4. Ошибка выделения памяти ---------- */

    cout << "\nTrying a huge allocation:\n";

    try {
        // Пытаемся выделить очень большой массив.
        // Размер храним в переменной, иначе компилятор может
        // отклонить массив ещё на этапе компиляции.
        size_t huge_count = 1000000000000000000ULL;
        int *huge = new int[huge_count];

        // Сюда обычно не дойдём, потому что new бросит исключение.
        delete[] huge;
    }
    catch (const bad_alloc& error) {
        // Обычный new при неудаче бросает bad_alloc.
        cout << "bad_alloc: " << error.what() << '\n';
    }

    cout << "\nTrying new (nothrow):\n";

    // Форма new (nothrow) не бросает исключение,
    // а возвращает nullptr при ошибке.
    size_t huge_count = 1000000000000000000ULL;
    int *other = new (nothrow) int[huge_count];

    if (other == nullptr) {
        cerr << "Allocation failed\n";
    }
    else {
        cout << "Allocation OK\n";
        delete[] other;
    }

    return 0;
}

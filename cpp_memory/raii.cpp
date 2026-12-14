/*
 * Часть III. RAII: vector и unique_ptr.
 * Пункт 5.6 методички.
 *
 * RAII (Resource Acquisition Is Initialization) -
 * ресурс живёт столько же, сколько объект.
 * Память освобождается автоматически, вручную free/delete не нужны.
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;  // чтобы не писать std:: перед vector, unique_ptr и т.д.

// Структура для демонстрации автоматического вызова деструктора.
struct Student {
    string name;

    // Конструктор вызывается при создании объекта.
    Student()
    {
        cout << "Student constructor\n";
    }

    // Деструктор вызывается автоматически, когда объект уничтожается.
    ~Student()
    {
        cout << "Student destructor\n";
    }
};

int main()
{
    /* ---------- Было бы так с malloc/realloc/free ----------
     *
     * int *data = malloc(n * sizeof *data);
     * ...
     * free(data);
     *
     * А с vector всё делается автоматически.
     */

    // vector сам хранит динамический массив внутри.
    vector<int> data;

    // push_back добавляет элемент в конец.
    // Если места не хватает, vector сам расширяет память.
    for (int i = 0; i < 10; ++i)
        data.push_back(i * i);

    cout << "vector:";
    for (int value : data)
        cout << ' ' << value;
    cout << "\nsize = " << data.size() << '\n';

    /* ---------- unique_ptr ---------- */

    // unique_ptr владеет объектом один.
    // Когда unique_ptr уничтожается, он сам делает delete.
    auto value = make_unique<int>(304);
    cout << "\nunique_ptr value = " << *value << '\n';

    // Отдельный блок { ... }, чтобы увидеть момент уничтожения объекта.
    {
        auto student = make_unique<Student>();

        // Через -> обращаемся к полям объекта.
        student->name = "Ivan";
        cout << "student name = " << student->name << '\n';

        // delete писать не нужно: в конце блока память освободится сама.
    }

    cout << "end of main\n";

    return 0;
}

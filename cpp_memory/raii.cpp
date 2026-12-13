/*
 * Часть III. RAII: std::vector и std::unique_ptr.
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

struct Student {
    std::string name;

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
    /* ---------- Было бы так с malloc/realloc/free ----------
     *
     * int *data = malloc(n * sizeof *data);
     * ...
     * free(data);
     *
     * А с vector всё делается автоматически.
     */

    std::vector<int> data;

    for (int i = 0; i < 10; ++i)
        data.push_back(i * i);   /* vector сам расширяет память */

    std::cout << "vector:";
    for (int value : data)
        std::cout << ' ' << value;
    std::cout << "\nsize = " << data.size() << '\n';

    /* ---------- unique_ptr ---------- */

    auto value = std::make_unique<int>(304);
    std::cout << "\nunique_ptr value = " << *value << '\n';

    {
        auto student = std::make_unique<Student>();

        student->name = "Ivan";
        std::cout << "student name = " << student->name << '\n';

        /* delete писать не нужно: в конце блока память освободится сама. */
    }

    std::cout << "end of main\n";

    return 0;
}

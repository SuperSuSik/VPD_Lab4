/*
 * Часть X. Измерение производительности.
 * Сравниваем uint16_t, uint32_t и uint64_t как типы разрядных блоков
 * при сложении 4096-битных чисел.
 *
 * Каждый вариант запускается RUNS раз (по умолчанию 10).
 * Считаем минимум, максимум, среднее и медиану.
 *
 * Сборка и запуск - см. README (отдельно с -O0 и -O2).
 */

/*
 * Шаблон (template) - это заготовка функции. Компилятор сам создаёт
 * отдельную версию для каждого типа: uint16_t, uint32_t, uint64_t.
 * Поэтому одна функция measure() работает для трёх разных типов блоков.
 */

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <type_traits>
#include <vector>

/* Для 64-битных блоков нужен 128-битный промежуточный тип.
   Это расширение GCC/Clang, а не требование стандарта C++. */
#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 UInt128;
#else
using UInt128 = unsigned long long;
#endif

template <typename Limb>
using Wide = std::conditional_t<sizeof(Limb) == 8, UInt128, uint64_t>;

template <typename Limb>
std::vector<double> measure(int bits, int runs, int inner_reps)
{
    const size_t count = (size_t)bits / (8 * sizeof(Limb));

    std::vector<Limb> a(count), b(count), result(count);

    /* Заполняем данные предсказуемо, чтобы все варианты были равны. */
    for (size_t i = 0; i < count; ++i) {
        a[i] = (Limb)(i * 2654435761u + 1);
        b[i] = (Limb)(i * 40503u + 7);
    }

    volatile Limb sink = 0;   /* чтобы компилятор не выбросил вычисления */
    std::vector<double> times;

    for (int run = 0; run < runs; ++run) {
        auto start = std::chrono::steady_clock::now();

        for (int rep = 0; rep < inner_reps; ++rep) {
            Wide<Limb> carry = 0;

            for (size_t i = 0; i < count; ++i) {
                Wide<Limb> sum = static_cast<Wide<Limb>>(a[i])
                               + static_cast<Wide<Limb>>(b[i])
                               + carry;

                result[i] = (Limb)sum;
                carry = sum >> (8 * sizeof(Limb));
            }

            sink = (Limb)(sink + result[rep % count] + (Limb)carry);
        }

        auto finish = std::chrono::steady_clock::now();

        double micro =
            std::chrono::duration<double, std::micro>(finish - start).count();

        times.push_back(micro);
    }

    /* Используем sink, чтобы он точно не был отброшен. */
    if (sink == 12345)
        std::cout << "";

    return times;
}

void print_stats(const char *name, const std::vector<double>& times,
                 int inner_reps, size_t limbs)
{
    std::vector<double> sorted = times;
    std::sort(sorted.begin(), sorted.end());

    double min_value = sorted.front();
    double max_value = sorted.back();

    double sum = 0.0;
    for (double value : sorted)
        sum += value;
    double mean = sum / (double)sorted.size();

    double median;
    size_t n = sorted.size();
    if (n % 2 == 1)
        median = sorted[n / 2];
    else
        median = (sorted[n / 2 - 1] + sorted[n / 2]) / 2.0;

    /* Одно сложение в наносекундах (по медиане). */
    double ns_per_add = median * 1000.0 / (double)inner_reps;

    std::cout << std::left << std::setw(10) << name
              << std::right << std::setw(8) << limbs
              << std::fixed << std::setprecision(2)
              << std::setw(12) << min_value
              << std::setw(12) << max_value
              << std::setw(12) << mean
              << std::setw(12) << median
              << std::setw(14) << ns_per_add << '\n';
}

template <typename Limb>
void run_variant(const char *name, int bits, int runs, int inner_reps)
{
    std::vector<double> times = measure<Limb>(bits, runs, inner_reps);
    size_t limbs = (size_t)bits / (8 * sizeof(Limb));
    print_stats(name, times, inner_reps, limbs);
}

int main()
{
#if defined(__OPTIMIZE__)
    const char *mode = "ON (-O1 or higher)";
#else
    const char *mode = "OFF (-O0)";
#endif

    const int bits = 4096;
    const int runs = 10;
    const int inner_reps = 20000;

    std::cout << "Compiler optimization: " << mode << '\n';
    std::cout << "Operands: " << bits << " bits, "
              << runs << " runs x " << inner_reps << " additions\n\n";

    std::cout << std::left << std::setw(10) << "Limb"
              << std::right << std::setw(8) << "limbs"
              << std::setw(12) << "min,us"
              << std::setw(12) << "max,us"
              << std::setw(12) << "mean,us"
              << std::setw(12) << "median,us"
              << std::setw(14) << "ns/add" << '\n';

    std::cout << std::string(80, '-') << '\n';

    run_variant<uint16_t>("uint16_t", bits, runs, inner_reps);
    run_variant<uint32_t>("uint32_t", bits, runs, inner_reps);

#if defined(__SIZEOF_INT128__)
    run_variant<uint64_t>("uint64_t", bits, runs, inner_reps);
#else
    std::cout << "uint64_t: not supported (no __int128)\n";
#endif

    return 0;
}

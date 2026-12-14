/*
 * Реализация двусвязного списка цифр.
 */

#include "digit.h"

#include <stdio.h>
#include <stdlib.h>

/* Инициализация: в начале список пустой. */
void bn_init(struct BigNumber *n)
{
    n->head = NULL;  // нет первого элемента
    n->tail = NULL;  // нет последнего элемента
    n->size = 0;     // цифр пока нет
}

/* Добавить цифру в начало числа.
   Например, было 23, добавили 1 -> стало 123. */
void bn_push_front(struct BigNumber *n, uint8_t digit)
{
    // Создаём новый узел в динамической памяти.
    Digit *node = malloc(sizeof *node);
    if (node == NULL)
        return;   /* для учебного примера просто выходим */

    // Заполняем новый узел.
    node->value = digit;
    node->prev = NULL;      // перед новым первым узла ничего нет
    node->next = n->head;   // следующий после него - старый первый

    // Если список не был пуст, у старого первого появляется prev.
    if (n->head != NULL)
        n->head->prev = node;
    else
        n->tail = node;   /* список был пуст: head и tail одинаковые */

    // Новый узел становится первым.
    n->head = node;
    ++n->size;
}

/* Добавить цифру в конец числа.
   Например, было 12, добавили 3 -> стало 123. */
void bn_push_back(struct BigNumber *n, uint8_t digit)
{
    // Создаём новый узел.
    Digit *node = malloc(sizeof *node);
    if (node == NULL)
        return;

    // Заполняем новый узел.
    node->value = digit;
    node->prev = n->tail;  // перед ним старый последний
    node->next = NULL;     // после него ничего нет

    // Если список не был пуст, старый последний теперь указывает на новый.
    if (n->tail != NULL)
        n->tail->next = node;
    else
        n->head = node;   /* список был пуст */

    // Новый узел становится последним.
    n->tail = node;
    ++n->size;
}

/* Создаём число из строки, например "12345". */
int bn_from_string(struct BigNumber *n, const char *str)
{
    // Идём по строке посимвольно до конца строки ('\0').
    for (size_t i = 0; str[i] != '\0'; ++i) {
        // Проверяем, что символ - цифра.
        if (str[i] < '0' || str[i] > '9')
            return 1;   /* не цифра */

        // Переводим символ '5' в число 5 и добавляем в конец.
        bn_push_back(n, (uint8_t)(str[i] - '0'));
    }

    return 0;
}

void bn_print_forward(const struct BigNumber *n)
{
    for (const Digit *p = n->head; p != NULL; p = p->next)
        printf("%u", (unsigned)p->value);
}

void bn_print_backward(const struct BigNumber *n)
{
    for (const Digit *p = n->tail; p != NULL; p = p->prev)
        printf("%u", (unsigned)p->value);
}

/* Освобождаем весь список.
   Важно: сначала запоминаем next, потом делаем free(p). */
void bn_free(struct BigNumber *n)
{
    Digit *p = n->head;

    // Идём по всем узлам.
    while (p != NULL) {
        // Сохраняем адрес следующего узла заранее,
        // потому что после free(p) читать p->next уже нельзя.
        Digit *next = p->next;

        // Освобождаем текущий узел.
        free(p);

        // Переходим к следующему.
        p = next;
    }

    // После освобождения обнуляем поля структуры.
    n->head = NULL;
    n->tail = NULL;
    n->size = 0;
}

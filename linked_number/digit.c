/*
 * Реализация двусвязного списка цифр.
 */

#include "digit.h"

#include <stdio.h>
#include <stdlib.h>

void bn_init(BigNumber *n)
{
    n->head = NULL;
    n->tail = NULL;
    n->size = 0;
}

void bn_push_front(BigNumber *n, uint8_t digit)
{
    Digit *node = malloc(sizeof *node);
    if (node == NULL)
        return;   /* для учебного примера просто выходим */

    node->value = digit;
    node->prev = NULL;
    node->next = n->head;

    if (n->head != NULL)
        n->head->prev = node;
    else
        n->tail = node;   /* список был пуст */

    n->head = node;
    ++n->size;
}

void bn_push_back(BigNumber *n, uint8_t digit)
{
    Digit *node = malloc(sizeof *node);
    if (node == NULL)
        return;

    node->value = digit;
    node->prev = n->tail;
    node->next = NULL;

    if (n->tail != NULL)
        n->tail->next = node;
    else
        n->head = node;   /* список был пуст */

    n->tail = node;
    ++n->size;
}

/* Создаём число из строки, например "12345". */
int bn_from_string(BigNumber *n, const char *s)
{
    for (size_t i = 0; s[i] != '\0'; ++i) {
        if (s[i] < '0' || s[i] > '9')
            return 1;   /* не цифра */

        bn_push_back(n, (uint8_t)(s[i] - '0'));
    }

    return 0;
}

void bn_print_forward(const BigNumber *n)
{
    for (const Digit *p = n->head; p != NULL; p = p->next)
        printf("%u", (unsigned)p->value);
}

void bn_print_backward(const BigNumber *n)
{
    for (const Digit *p = n->tail; p != NULL; p = p->prev)
        printf("%u", (unsigned)p->value);
}

void bn_free(BigNumber *n)
{
    Digit *p = n->head;

    while (p != NULL) {
        Digit *next = p->next;
        free(p);
        p = next;
    }

    n->head = NULL;
    n->tail = NULL;
    n->size = 0;
}

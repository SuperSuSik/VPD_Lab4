/*
 * Часть VII. Десятичное число на двусвязном списке цифр.
 */

#ifndef DIGIT_H
#define DIGIT_H

#include <stddef.h>
#include <stdint.h>

/* Один узел: цифра и два указателя. */
typedef struct Digit {
    uint8_t value;       /* цифра 0..9 */
    struct Digit *prev;
    struct Digit *next;
} Digit;

/* Само число: храним начало, конец и количество цифр.
 * typedef здесь не обязателен: в методичке для этой структуры он не задан.
 * Поэтому используем обычное имя struct BigNumber. */
struct BigNumber {
    Digit *head;    /* указатель на первую цифру */
    Digit *tail;    /* указатель на последнюю цифру */
    size_t size;    /* сколько цифр в числе */
};

void bn_init(struct BigNumber *n);
int  bn_from_string(struct BigNumber *n, const char *s);
void bn_push_front(struct BigNumber *n, uint8_t digit);
void bn_push_back(struct BigNumber *n, uint8_t digit);
void bn_print_forward(const struct BigNumber *n);
void bn_print_backward(const struct BigNumber *n);
void bn_free(struct BigNumber *n);

#endif

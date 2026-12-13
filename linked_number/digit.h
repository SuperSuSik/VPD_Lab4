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

/* Само число: храним начало, конец и количество цифр. */
typedef struct {
    Digit *head;
    Digit *tail;
    size_t size;
} BigNumber;

void bn_init(BigNumber *n);
int  bn_from_string(BigNumber *n, const char *s);
void bn_push_front(BigNumber *n, uint8_t digit);
void bn_push_back(BigNumber *n, uint8_t digit);
void bn_print_forward(const BigNumber *n);
void bn_print_backward(const BigNumber *n);
void bn_free(BigNumber *n);

#endif

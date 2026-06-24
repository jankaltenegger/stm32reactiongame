#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_send(char c);
void uart_print(const char *s);
void uart_print_num(uint32_t n);

#endif // UART_H

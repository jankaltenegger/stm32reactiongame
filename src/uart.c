#include "uart.h"
#include "registers.h"

void uart_send(char c) {
  while (!(USART2_SR & (1U << 7))) {
  }
  USART2_DR = c;
}

void uart_print(const char *s) {
  while (*s) {
    uart_send(*s++);
  }
}

void uart_print_num(uint32_t n) {
  char buf[11];
  int i = 10;
  buf[i--] = '\0';
  if (n == 0) {
    buf[i--] = '0';
  } else {
    while (n > 0 && i >= 0) {
      buf[i--] = '0' + (n % 10);
      n /= 10;
    }
  }
  uart_print(&buf[i + 1]);
}

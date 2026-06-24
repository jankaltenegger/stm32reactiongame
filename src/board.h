#ifndef BOARD_H
#define BOARD_H

#define BTN_PIN 0U
#define TX_PIN 2U
#define LED_PIN 8U

// Configure clocks, GPIO, USART2, TIM2 and the EXTI0 button interrupt.
void board_init(void);

#endif // BOARD_H

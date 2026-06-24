#include "board.h"
#include "registers.h"

void board_init(void) {
  RCC_AHB1ENR |= (1U << 0); // Enable clock for GPIOA
  (void)RCC_AHB1ENR;
  RCC_APB1ENR |= (1U << 0); // Enable clock for TIM2
  (void)RCC_APB1ENR;
  RCC_APB1ENR |= (1U << 17); // Enable clock for USART2
  (void)RCC_APB1ENR;
  RCC_APB2ENR |= (1U << 14); // Enable clock for SYSCFG
  (void)RCC_APB2ENR;

  // Set GPIOA pin 8 as output (LED)
  GPIOA_MODER &= ~(3U << (LED_PIN * 2));
  GPIOA_MODER |= (1U << (LED_PIN * 2));

  // Set GPIOA pin 0 as input with pull-up (Button)
  GPIOA_MODER &= ~(3U << (BTN_PIN * 2));
  GPIOA_PUPDR &= ~(3U << (BTN_PIN * 2));
  GPIOA_PUPDR |= (1U << (BTN_PIN * 2));

  GPIOA_MODER &= ~(3U << (TX_PIN * 2));
  GPIOA_MODER |= (2U << (TX_PIN * 2)); // Alternate function for USART2 TX
  GPIOA_AFRL &= ~(0xFU << (TX_PIN * 4));
  GPIOA_AFRL |= (7U << (TX_PIN * 4));

  USART2_BRR = 0x8B;                    // Set baud rate to 115200
  USART2_CR1 |= (1U << 3) | (1U << 13); // TE | UE

  // TIM2 configuration: Prescaler and Auto-Reload for 1 MHz timer clock
  TIM2_PSC = 15;
  TIM2_ARR = ~0U;
  TIM2_EGR |= (1U << 0);
  TIM2_CR1 |= (1U << 0);

  SYSCFG_EXTICR1 &= ~(0xFU << (BTN_PIN * 4));

  // Unmask EXTI line for button pin
  EXTI_IMR |= (1U << BTN_PIN);

  // Disable Rising Trigger (Redundant/Explicit)
  EXTI_RTSR &= ~(1U << BTN_PIN);
  // Enable Falling Trigger
  EXTI_FTSR |= (1U << BTN_PIN);

  // Enable EXTI0 interrupt in NVIC (IRQ number 6)
  NVIC_ISER0 = (1U << 6);
}

#include "game.h"
#include "board.h"
#include "led.h"
#include "registers.h"
#include "uart.h"

#include <stdbool.h>
#include <stdint.h>

enum State { IDLE, ARMED, LIVE, RESULT };

volatile enum State state = IDLE;
volatile bool press_flag = false;
volatile uint32_t t1 = 0;

void EXTI0_IRQHandler(void) {
  EXTI_PR = (1U << BTN_PIN);
  static uint32_t last_press = 0;
  uint32_t now = TIM2_CNT;
  if (now - last_press < 80000U) {
    return;
  }
  last_press = now;
  t1 = now;
  press_flag = true;
}

void game_run(void) {
  uint32_t random_delay = 0;
  uint32_t t0 = 0;
  uint32_t armed_start = 0;
  uint32_t reaction = 0;

  while (1) {
    if (state == ARMED && (TIM2_CNT - armed_start) >= random_delay) {
      GPIOA_ODR |= (1U << LED_PIN);
      t0 = TIM2_CNT;
      state = LIVE;
    }

    if (press_flag) {
      press_flag = false;
      uint32_t press_time = t1;
      switch (state) {
      case IDLE:
        random_delay = 1000000 + (press_time % 4000000);
        armed_start = TIM2_CNT;
        state = ARMED;
        break;
      case ARMED:
        flash(5, 60000, 60000); // Cheater!
        state = IDLE;
        break;
      case LIVE:
        reaction = press_time - t0;
        GPIOA_ODR &= ~(1U << LED_PIN);
        uart_print("Reaction time: ");
        uart_print_num(reaction);
        uart_print(" us\r\n");
        flash(2, 200000, 150000);
        GPIOA_ODR |= (1U << LED_PIN);
        press_flag = false;
        state = RESULT;
        break;
      case RESULT:
        GPIOA_ODR &= ~(1U << LED_PIN);
        press_flag = false;
        state = IDLE;
        break;
      }
    }
  }
}

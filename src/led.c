#include "led.h"
#include "board.h"
#include "registers.h"

void flash(uint32_t times, uint32_t on_us, uint32_t off_us) {
  for (uint32_t i = 0; i < times; i++) {
    GPIOA_ODR |= (1U << LED_PIN);
    uint32_t s = TIM2_CNT;

    while ((TIM2_CNT - s) < on_us) {
    }

    GPIOA_ODR &= ~(1U << LED_PIN);
    s = TIM2_CNT;

    while ((TIM2_CNT - s) < off_us) {
    }
  }
}

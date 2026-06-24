#ifndef REGISTERS_H
#define REGISTERS_H

#include <stdint.h>

#define PERIPH_BASE 0x40000000UL
#define APB1PERIPH_BASE (PERIPH_BASE + 0x00000000UL)
#define APB2PERIPH_BASE (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE (PERIPH_BASE + 0x00020000UL)

#define RCC_BASE (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE (AHB1PERIPH_BASE + 0x0000UL)
#define TIM2_BASE (APB1PERIPH_BASE + 0x0000UL)
#define SYSCFG_BASE (APB2PERIPH_BASE + 0x3800UL)
#define EXTI_BASE (APB2PERIPH_BASE + 0x3C00UL)
#define USART2_BASE (APB1PERIPH_BASE + 0x4400UL)

#define RCC_AHB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x30UL))
#define RCC_APB1ENR (*(volatile uint32_t *)(RCC_BASE + 0x40UL))
#define RCC_APB2ENR (*(volatile uint32_t *)(RCC_BASE + 0x44UL))

#define GPIOA_MODER (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIOA_ODR (*(volatile uint32_t *)(GPIOA_BASE + 0x14UL))
#define GPIOA_PUPDR (*(volatile uint32_t *)(GPIOA_BASE + 0x0CUL))
#define GPIOA_AFRL (*(volatile uint32_t *)(GPIOA_BASE + 0x20UL))

#define SYSCFG_EXTICR1 (*(volatile uint32_t *)(SYSCFG_BASE + 0x08UL))

#define EXTI_IMR (*(volatile uint32_t *)(EXTI_BASE + 0x00UL))
#define EXTI_RTSR (*(volatile uint32_t *)(EXTI_BASE + 0x08UL))
#define EXTI_FTSR (*(volatile uint32_t *)(EXTI_BASE + 0x0CUL))
#define EXTI_PR (*(volatile uint32_t *)(EXTI_BASE + 0x14UL))

#define NVIC_ISER0 (*(volatile uint32_t *)0xE000E100UL)

#define USART2_BRR (*(volatile uint32_t *)(USART2_BASE + 0x08UL))
#define USART2_CR1 (*(volatile uint32_t *)(USART2_BASE + 0x0CUL))
#define USART2_SR (*(volatile uint32_t *)(USART2_BASE + 0x00UL))
#define USART2_DR (*(volatile uint32_t *)(USART2_BASE + 0x04UL))

#define TIM2_PSC (*(volatile uint32_t *)(TIM2_BASE + 0x28UL))
#define TIM2_ARR (*(volatile uint32_t *)(TIM2_BASE + 0x2CUL))
#define TIM2_CR1 (*(volatile uint32_t *)(TIM2_BASE + 0x00UL))
#define TIM2_EGR (*(volatile uint32_t *)(TIM2_BASE + 0x14UL))
#define TIM2_CNT (*(volatile uint32_t *)(TIM2_BASE + 0x24UL))

#endif // REGISTERS_H

#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;

int main(void);

void Reset_Handler(void) {
  uint32_t *src = &_sidata;
  uint32_t *dst = &_sdata;
  while (dst < &_edata)
    *dst++ = *src++;

  for (dst = &_sbss; dst < &_ebss;)
    *dst++ = 0;

  main();

  while (1) {
  }
}

void Default_Handler(void) {
  while (1) {
  }
}

void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

typedef void (*isr_t)(void);

__attribute__((section(".isr_vector")))
const isr_t vector_table[] = {
    (isr_t)&_estack,        // Initial Stack Pointer
    Reset_Handler,          // Reset Handler
    NMI_Handler,            // NMI Handler
    HardFault_Handler,      // Hard Fault Handler
    MemManage_Handler,      // MPU Fault Handler
    BusFault_Handler,       // Bus Fault Handler
    UsageFault_Handler,     // Usage Fault Handler
    0,                      // Reserved
    0,                      // Reserved
    0,                      // Reserved
    0,                      // Reserved
    SVC_Handler,            // SVCall Handler
    DebugMon_Handler,       // Debug Monitor Handler
    0,                      // Reserved
    PendSV_Handler,         // PendSV Handler
    SysTick_Handler,         // SysTick Handler
    WWDG_IRQHandler,        // Window Watchdog
    PVD_IRQHandler,         // PVD through EXTI Line detection
    TAMP_STAMP_IRQHandler,  // Tamper and TimeStamp interrupts through the EXTI line
    RTC_WKUP_IRQHandler,    // RTC Wakeup interrupt through the EXTI line
    FLASH_IRQHandler,       // Flash global interrupt
    RCC_IRQHandler,         // RCC global interrupt
    EXTI0_IRQHandler,       // EXTI Line0 interrupt
};

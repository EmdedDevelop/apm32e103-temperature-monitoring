// startup.c - Startup code for APM32E103RCT6 Cortex-M3
#include <stdint.h>

// Векторы прерываний
typedef void (*ISR_Handler)(void);

// Метка вершины стека из скрипта линкера
extern uint32_t _estack[];

// Объявления обработчиков прерываний (weak)
void Reset_Handler(void) __attribute__((noreturn));
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

/* --- Прерывания периферии APM32 --- */
void TIM1_BRK_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

void Default_Handler(void);

// Таблица векторов прерываний
__attribute__((section(".isr_vector"), used))
const ISR_Handler vector_table[] = {
    (ISR_Handler)_estack,                       // 0: Указатель стека
    Reset_Handler,                               // 1: Reset Handler
    NMI_Handler,                                 // 2: NMI Handler
    HardFault_Handler,                           // 3: Hard Fault Handler
    MemManage_Handler,                           // 4: MPU Fault Handler
    BusFault_Handler,                            // 5: Bus Fault Handler
    UsageFault_Handler,                          // 6: Usage Fault Handler
    0, 0, 0, 0,                                  // 7-10: Reserved
    SVC_Handler,                                 // 11: SVCall Handler
    DebugMon_Handler,                            // 12: Debug Monitor Handler
    0,                                           // 13: Reserved
    PendSV_Handler,                              // 14: PendSV Handler
    SysTick_Handler,                             // 15: SysTick Handler

/* --- Прерывания периферии (Внешние IRQ) --- */
    0, 0, 0, 0, 0, 0,                            // 0-5: WWDG, PVD, TAMPER, RTC, FLASH, RCC
    0, 0, 0, 0, 0,                               // 6-10: EXTI0, EXTI1, EXTI2, EXTI3, EXTI4
    0, 0, 0, 0, 0, 0, 0,                         // 11-17: DMA Channels 1-7
    0, 0, 0, 0, 0, 0,                            // 18-23: ADC1_2, USB_HP, USB_LP, CAN_RX1, CAN_SCE, EXTI9_5
    TIM1_BRK_IRQHandler,                         // 24: TIM1_BRK
    TIM1_UP_IRQHandler,                          // 25: TIM1_UP
    0,                                           // 26: TIM1_TRG_COM
    0,                                           // 27: TIM1_CC
    0,                                           // 28: TIM2
    0,                                           // 29: TIM3
    0,                                           // 30: TIM4
    I2C1_EV_IRQHandler,                          // 31: I2C1 Event
    I2C1_ER_IRQHandler,                          // 32: I2C1 Error
    0,                                           // 33: I2C2 EV
    0,                                           // 34: I2C2 ER
    0,                                           // 35: SPI1
    0,                                           // 36: SPI2
    USART1_IRQHandler,                           // 37: USART1
};

// Объявления внешних переменных линкера
extern uint32_t _start_data_load[];
extern uint32_t _start_data[];
extern uint32_t _end_data[];
extern uint32_t _start_bss[];
extern uint32_t _end_bss[];
extern int main(void);


void Reset_Handler(void) {
    volatile uint32_t *src = _start_data_load;
    volatile uint32_t *dst = _start_data;
    
    while (dst < _end_data) {
        *dst++ = *src++;
    }
    
    dst = _start_bss;
    while (dst < _end_bss) {
        *dst++ = 0;
    }
    
    main();
    
    while(1) {
        __asm volatile ("nop");
    }
}

// Обработчик по умолчанию
void Default_Handler(void) {
    while(1) {
        __asm volatile ("nop");
    }
}


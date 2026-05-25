#include "system.h"
#include "gpio.h"


void GPIOC_Init(void) {
    // 1. Включаем тактирование порта GPIOC
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    
    GPIOC->CRH &= ~(GPIO_CRH_PIN15);
    // MODE15 = 10b (Output 2MHz), CNF15 = 00 (Push-Pull)
    GPIOC->CRH |= GPIO_CRH_MODE15_1;    
}


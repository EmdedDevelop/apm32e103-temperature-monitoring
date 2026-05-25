#include "system.h"




void System_Init(void) {

    RCC->CR |= RCC_CR_HSION;            // Включение HSI (High Speed Internal)
    RCC->CFGR &= (uint32_t)0xF8FF0000;  // Сброс SW, HPRE, PPRE1, PPRE2, ADCPRE, MCO
    RCC->CR &= (uint32_t)0xFEF6FFFF;    // Сброс HSEON, CSSON, PLLON
    RCC->CR &= (uint32_t)0xFFFBFFFF;    // Сброс HSEBYP
    RCC->CIR = 0x00000000;  	      // Сброс регистра прерываний тактирования

    RCC->CR |= RCC_CR_HSEON;            // Включаем внешний кварц (HSE)
    
    /* Ждем, пока HSE будет стабилен */
    while((RCC->CR & RCC_CR_HSERDY) == 0);    
    
    /* Настройка делителей шин (SYSCLK=72MHz, PCLK1=36MHz, PCLK2=72MHz) */
    RCC->CFGR |= (RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1);

    /* Настройка PLL: PLLCLK = HSE * 9 = 72 МГц */
    RCC->CFGR &= ((uint32_t)~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMUL));
    RCC->CFGR |= (uint32_t)(RCC_CFGR_PLLSRC_HSE | RCC_CFGR_PLLMUL9);

    /* Включение PLL */
    RCC->CR |= RCC_CR_PLLON;

    /* Ждём готовности PLL */
    while((RCC->CR & RCC_CR_PLLRDY) == 0);

    /* Настраиваем Flash-память перед переключением на высокую частоту */
    uint32_t flash_acr = FLASH->ACR;
    flash_acr &= ~FLASH_ACR_LATENCY; 
    flash_acr |= (FLASH_ACR_LATENCY_2 | FLASH_ACR_PRFTBE);
    FLASH->ACR = flash_acr;

    /* Переключаемся на использование PLL в качестве системного источника */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;

    /* Ждём переключения */
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}


void SysTick_Delay_ms(uint32_t ms) {
    
    // При частоте ядра 72 МГц на 1 мс приходится 72 000 тактов
    SysTick->LOAD = 72000 - 1;
    
    while(ms > 0) {    
    	// Сбрасываем текущее значение таймера в 0
    	SysTick->VAL = 0;
    
    	// Запускаем таймер от ядра, без прерываний, включаем счетчик
    	SysTick->CTRL = SysTick_CTRL_CLKSOURCE | SysTick_CTRL_ENABLE;
    
    	// Ждем, пока таймер досчитает до нуля
    	while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG) == 0);
    
    	ms--;
    }
    
    // Выключаем SysTick
    SysTick->CTRL = 0;
}




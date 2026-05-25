#include <system.h>
#include "timer.h"



static volatile MeasureState MeasureTimer = {
    .timer_counter = 0,
    .measure_flag = false
};

static volatile BlinkState BlinkTimer = {
    .blink_counter = 0,
    .blink_active = false
};



void TIM1_UP_IRQHandler(void) {
    if(TIM1->SR & TIM_SR_UIF) {
        TIM1->SR &= ~TIM_SR_UIF; // Сброс флага
        
        // 1. Взводим measure_flag каждую минуту
        MeasureTimer.timer_counter++;
        if(MeasureTimer.timer_counter >= MEASURE_PERIOD) {
            MeasureTimer.timer_counter = 0;
            MeasureTimer.measure_flag = true;
        }
        
        if (BlinkTimer.blink_active) {
        // 2. Мигаем с частотой 1 Гц в течение 10 секунд
            if (BlinkTimer.blink_counter < BLINK_PERIOD) {
                BlinkTimer.blink_counter++;
                GPIOC->ODR ^= GPIO_PIN_15; 
            } else {
                BlinkTimer.blink_active = false;
                BlinkTimer.blink_counter = 0;
                GPIOC->BRR = GPIO_PIN_15; 
            }
        }
    }
}



void TIM1_Init(void) {
    // Включаем тактирование таймера TIM1 на APB2
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
    
    // Настройка делителя (Таймер тикает с частотой 10 кГц)
    TIM1->PSC = 7200 - 1; 
    
    // Настройка автоперезагрузки (переполнение каждые 0.5 секунды)
    TIM1->ARR = 5000 - 1; 
    
    // Принудительно применяем настройки регистров PSC и ARR
    TIM1->EGR |= TIM_EGR_UG; 
    
    // Очищаем Update Interrupt Flag в регистре состояния
    TIM1->SR &= ~TIM_SR_UIF;
    
    // Разрешаем прерывание по переполнению
    TIM1->DIER |= TIM_DIER_UIE;    
}



/**
 * @brief  Проверка флага о запуске чтения температуры с датчиков
 * @retval true - пора читать показания, false - еще рано
 */
bool IsMeasureFlag(void) {
    bool status = MeasureTimer.measure_flag;
    if (status) {
        MeasureTimer.measure_flag = false; 
    }
    return status;
}


void Set_blink_active(void) {
    BlinkTimer.blink_counter = 0;
    BlinkTimer.blink_active = true;
}


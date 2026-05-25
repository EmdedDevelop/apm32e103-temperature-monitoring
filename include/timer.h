#ifndef TIMER_H
#define TIMER_H


#define MEASURE_PERIOD  120  // 120 * 0.5 сек = 1 минута
#define BLINK_PERIOD    20   // 20 * 0.5 сек = 10 секунд


typedef struct {
    uint16_t timer_counter;
    bool measure_flag;      // флаг о том, что пора считывать измерения
}MeasureState;


typedef struct {
    uint8_t blink_counter;
    bool blink_active;  // флаг о том, что нужно мигать светодиодом
}BlinkState;





static inline void Timer1Start(void) {
    TIM1->CR1 |= TIM_CR1_CEN;
    NVIC->ISER[TIM1_UP_IRQn >> 5] = (1UL << (TIM1_UP_IRQn & 0x1F));
}

void TIM1_Init(void);
bool IsMeasureFlag(void);
void Set_blink_active(void);

#endif

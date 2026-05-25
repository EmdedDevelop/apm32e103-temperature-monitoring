#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>
#include <stdbool.h>
#include "apm32e103.h"



enum error_flags {
   NO_SENSOR_ERROR = 0x0,
   SENSOR0_ERROR   = 0x1,
   SENSOR1_ERROR   = 0x2,
   SENSOR2_ERROR   = 0x4
};





void System_Init(void);
void SysTick_Delay_ms(uint32_t ms);

#endif // SYSTEM_H

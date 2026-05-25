#include "system.h"
#include "i2c.h"
#include "uart.h"
#include "mcp9808.h"
#include "timer.h"
#include "gpio.h"




static void ReadSensorsAndSendUART(void) {
    float temperature[2];
        
    uint8_t errors = ReadAllSensors(temperature);
    
     // Если произошел сбой чтения
    if (errors != NO_SENSOR_ERROR) {
        // Переинициализируем I2C
        I2C_Init(); 
    }
    
    SendTempstoUART(errors, temperature);
}


int main(void) {
    
    System_Init();
    
    TIM1_Init();    
 
    UART_Init(BAUDRATE);    
   
    I2C_Init();
    
    GPIOC_Init();
    
    // Инициализация термодатчиков MCP9808
    uint8_t init_error = NO_SENSOR_ERROR;
    if (!MCP9808_Init(SENSOR0_ADDR)) init_error |= SENSOR0_ERROR;
    if (!MCP9808_Init(SENSOR1_ADDR)) init_error |= SENSOR1_ERROR;
    if (init_error)
       UART_SendSendorFault(init_error);

    // Даем датчикам время на первое измерение 
    // после подачи питания (штатные 250 мс + 50 мс для перестраховки)
    SysTick_Delay_ms(300);

    // Считываем первые показания температуры
    ReadSensorsAndSendUART();    
    
    // запускаем таймер 
    Timer1Start();
 
    while(1) {
        if(IsMeasureFlag()) {
	        ReadSensorsAndSendUART();
        }
        
        if (UART_CheckCommand()) {
          // Если мигание уже идет, продлим еще на 10 сек
            Set_blink_active(); 
        }        
    }
    
    return 0;
}


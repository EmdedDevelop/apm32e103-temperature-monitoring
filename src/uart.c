#include <system.h>
#include "uart.h"



void UART_Init(uint32_t baudrate) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    GPIOA->CRH &= ~(GPIO_CRH_PIN9 | GPIO_CRH_PIN10);
    GPIOA->CRH |= GPIO_CRH_MODE9_1 | GPIO_CRH_CNF9_1; // PA9: Output / 2 MHz / Alt Function Push-Pull
    GPIOA->CRH |= GPIO_CRH_CNF10_0;                   // PA10: Input / Floating Input

    uint16_t div = 72000000 / baudrate;     
    USART1->BRR = div;

    // Включаем TX, RX and USART1 module
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;

}


static void UART_Transmit(const char* data, uint16_t size) {
    for(uint16_t i = 0; i < size; i++) {

        while(!(USART1->SR & USART_SR_TXE));        
        USART1->DR = (uint8_t)data[i];
    } 
}


/**
 * @brief  Преобразование значения типа float в строку ASCII
 * @param  out_str: Указатель на буфер char
 * @param  temp:   Значение температуры типа float
 */
static char* FloatToStr(char *out_str, float temp) {
    // Обработка знака
    if (temp < 0.0f) {
        *out_str++ = '-';
        temp = -temp; 
    } else {
        *out_str++ = ' '; // Пробел для выравнивания
    }

    // Добавка для математического округления
    temp += 0.005f; 

    // Выделяем целую часть (градусы)
    uint16_t int_part = (uint16_t)temp;

    // Выделяем дробную часть в виде сотых долей (две цифры после запятой)
    uint8_t frac_part = (uint8_t)((temp - (float)int_part) * 100.0f);

    // Разбиваем на сотни, десятки, единицы
    uint8_t hundreds = int_part / 100;
    uint8_t tens     = (int_part % 100) / 10;
    uint8_t units    = int_part % 10;

    // Пишем цифры в буфер, только если они значащие
    if (hundreds > 0) {
        *out_str++ = (char)(0x30 + hundreds);
        *out_str++ = (char)(0x30 + tens);
    } else if (tens > 0) {
        *out_str++ = (char)(0x30 + tens);
    }
    *out_str++ = (char)(0x30 + units); // Единицы пишем безусловно

    // Запятая
    *out_str++ = '.';

    // Пишем две дробных цифры после запятой
    *out_str++ = (char)(0x30 + (frac_part / 10));
    *out_str++ = (char)(0x30 + (frac_part % 10));

    return out_str;
}


/**
 * @brief  Формирование ASCII-строки на основе показаний с двух датчиков
 *         и отправка полученной строки в UART
 * @param  error:        флаги ошибок при чтении данных с датчиков
 * @param  temperature:  указатель на массив температур типа float
 */
void SendTempstoUART(const uint8_t error, const float *temperature) {
   char tx_buffer[48];
   char *ptr = tx_buffer;

   // --- 1. Формируем строку для Датчика 1 ---
   *ptr++ = 'T'; 
   *ptr++ = '1'; 
   *ptr++ = ' '; 
   *ptr++ = '='; 

   if (error & SENSOR0_ERROR) {
      *ptr++ = 'E'; 
      *ptr++ = 'R'; 
      *ptr++ = 'R'; // ERROR
   } else {
      ptr = FloatToStr(ptr, temperature[0]); // Записали первую температуру
   }

   *ptr++ = ';'; 
   *ptr++ = ' '; 

// --- 2. Формируем строку для Датчика 2 ---
    *ptr++ = 'T'; 
    *ptr++ = '2'; 
    *ptr++ = ' '; 
    *ptr++ = '='; 

    if (error & SENSOR1_ERROR) {
        *ptr++ = 'E'; 
        *ptr++ = 'R'; 
        *ptr++ = 'R'; // ERROR
    } else {
        ptr = FloatToStr(ptr, temperature[1]); // Записали вторую температуру
    }

    *ptr++ = ';'; 

// --- 3. Добавляем символы переноса и закрываем строку  ---
    *ptr++ = '\r'; 
    *ptr++ = '\n'; 
    *ptr = '\0';

    uint8_t len = ptr - tx_buffer;    
    UART_Transmit(tx_buffer, len);
}


/**
 * @brief  Отправка в UART сообщения об ошибке инициализации датчика(ов)
 */
void UART_SendSendorFault(uint8_t init_error) {
    if (init_error == (SENSOR0_ERROR | SENSOR1_ERROR)) {
        UART_Transmit("[ERROR] Both sensors initialization failed\r\n", 44);
    }
    else if (init_error == SENSOR0_ERROR) {
        UART_Transmit("[ERROR] Sensor0 initialization failed\r\n", 39);
    }
    else if (init_error == SENSOR1_ERROR) {
        UART_Transmit("[ERROR] Sensor1 initialization failed\r\n", 39);
    }       
}


/**
 * @brief  Проверка, была ли нажата клавиша ENTER в терминале
 *         + сброс ошибки переполнения (ORE).
 * @retval bool: true, если был принят символ ENTER (\r или \n), иначе false
 */
bool UART_CheckCommand(void) {
    uint32_t status_reg = USART1->SR;
    
    // Проверяем наличие символа или флага ошибки переполнения буфера
    if (status_reg & (USART_SR_RXNE | USART_SR_ORE)) {
        char c = (char)USART1->DR;  // очищаем оба бита
        
        if (c == '\r' || c == '\n') {
            return true; // Поймали ENTER!
        }
    }
    return false;
}



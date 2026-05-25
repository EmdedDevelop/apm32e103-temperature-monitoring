#include <system.h>
#include "i2c.h"




void I2C_Init() {
    
    // Включаем clock для GPIOB и I2C
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    
    // Сброс I2C1
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;
    
    // Конфигурация GPIO для I2C1 (PB6 - SCL, PB7 - SDA)
    GPIOB->CRL &= ~(GPIO_CRL_PIN6 | GPIO_CRL_PIN7);    
                    
    // MODE6 = 01 (10 MHz output mode), CNF6 = 11 (AlterFunc Open-Drain)
    GPIOB->CRL |= GPIO_CRL_MODE6_0 | GPIO_CRL_CNF6_0 | GPIO_CRL_CNF6_1; 
    // MODE7 = 01 (10 MHz output mode), CNF7 = 11 (AlterFunc Open-Drain)
    GPIOB->CRL |= GPIO_CRL_MODE7_0 | GPIO_CRL_CNF7_0 | GPIO_CRL_CNF7_1; 
        
    // Конфигурация I2C1   
    I2C1->CR2 = 36; // (APB1 = 36MHz)        
    
    // Standard mode (100kHz)
    I2C1->CCR = 36000000 / (2 * I2C_SPEED);       
    // TRISE = (tRise / tPCLK1) + 1;    
    // tRise = 1000ns
    // tPCLK1 = 1/36MHz = 27.7ns
    // TRISE = 1000/27.7 + 1 = 37
    I2C1->TRISE = 37;
    // Включаем I2C
    I2C1->CR1 |= I2C_CR1_PE; 
     // Включаем ACK
    I2C1->CR1 |= I2C_CR1_ACK;
}



/**
 * @brief  Выполнение START условия и отправка адреса ведомого.
 * @note   Функция оставляет шину I2C заблокированной, что позволяет 
 *         родительским функциям атомарно продолжить запись или чтение.
 * 
 * @param  addr: адрес I2C устройства.
 * @retval true - адрес успешно отправлен и устройство отозвалось (ACK); 
 *         false - таймаут шины или устройство не ответило (NACK).
 */
static bool I2C_WriteAddress(uint8_t addr) {
    uint16_t timeout;
    
    // Ждём освобождения шины
    timeout = I2C_TIMEOUT_MAX;
    while (I2C1->SR2 & I2C_SR2_BUSY) {
        if (--timeout == 0) return false;
    }

    // START условие
    I2C1->CR1 |= I2C_CR1_START;
    
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_SB)) {
        if (--timeout == 0) return false;
    }

    // Отправляем адрес устройства + бит записи (D0 = 0)
    I2C1->DR = (addr << 1);

    // Ожидание флага ADDR — устройство отозвалось на свой адрес
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)) {
        if (--timeout == 0) return false;
    }

    return true;
}



/**
 * @brief  Запись массива данных в выбранный регистр I2C устройства.
 * @details Реализует стандартный протокол Master Transmitter: 
 *          START -> ADDR(W) -> REG_ADDR -> DATA[0] -> ... -> DATA[N] -> STOP
 * 
 * @param  slave_addr: адрес ведомого устройства.
 * @param  reg_addr:   Адрес внутреннего регистра устройства для записи.
 * @param  data:       Указатель на буфер с данными для отправки.
 * @param  length:     Количество байт для передачи.
 * @retval true - успешная передача всех байт; false - сбой по таймауту.
 */
bool I2C_Write(uint8_t slave_addr, uint8_t reg_addr, const uint8_t *data, uint16_t length) {
    uint16_t timeout;
    volatile uint32_t temp;

    if (!I2C_WriteAddress(slave_addr)) return false;    
    
     // Сбрасываем флаг ADDR чтением регистров статуса SR1 и SR2
    temp = I2C1->SR1; temp = I2C1->SR2; (void)temp;

    // Отправляем адрес целевого регистра
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0) return false;
    }
    I2C1->DR = reg_addr;    

    // Отправляем полезные данные
    for (uint16_t i = 0; i < length; i++) {
        timeout = I2C_TIMEOUT_MAX;
        while (!(I2C1->SR1 & I2C_SR1_TXE)) {
            if (--timeout == 0) return false;
        }
        I2C1->DR = data[i];
    }

    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_BTF)) {
        if (--timeout == 0) return false;
    }

    I2C1->CR1 |= I2C_CR1_STOP;
    return true;
}


/**
 * @brief  Чтение массива данных из выбранного регистра I2C устройства.
 * @details Реализует сложный протокол со сменой направления:
 *          START -> ADDR(W) -> REG_ADDR -> RESTART -> ADDR(R) -> DATA_READ -> STOP.
 
 * @param  slave_addr: Адрес ведомого устройства.
 * @param  reg_addr:   Адрес внутреннего регистра устройства для чтения.
 * @param  data:       Указатель на буфер, куда будут сохранены принятые байты.
 * @param  length:     Количество байт для чтения.
 * @retval true - успешное чтение; false - сбой по таймауту.
 */
bool I2C_Read(uint8_t slave_addr, uint8_t reg_addr, uint8_t *data, uint16_t length) {
    uint32_t timeout;
    volatile uint32_t temp;

    // ФАЗА 1: ЗАПИСЬ АДРЕСА РЕГИСТРА 
    if (!I2C_WriteAddress(slave_addr)) return false;

    // Очищаем ADDR
    temp = I2C1->SR1; temp = I2C1->SR2; (void)temp;

    // Передаем адрес регистра, который хотим прочитать
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_TXE)) {
        if (--timeout == 0) return false;
    }
    I2C1->DR = reg_addr;

    // Ждём окончания физической передачи байта
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_BTF)) {
        if (--timeout == 0) return false;
    }


    // ФАЗА 2: Повторный START И ЧТЕНИЕ ДАННЫХ 
    I2C1->CR1 |= I2C_CR1_START;
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_SB)) {
        if (--timeout == 0) return false;
    }

    // Отправляем адрес устройства + бит чтения (D0 = 1)
    I2C1->DR = (slave_addr << 1) | 0x1;
    timeout = I2C_TIMEOUT_MAX;
    while (!(I2C1->SR1 & I2C_SR1_ADDR)) {
        if (--timeout == 0) return false;
    }

    // Принимаем данные
    if (length == 1) {
        I2C1->CR1 &= ~I2C_CR1_ACK;
        
        __asm volatile ("cpsid i");  // Делаем три строчки ниже атомарными
        temp = I2C1->SR1; 
        I2C1->CR1 |= I2C_CR1_STOP; // Взводим STOP строго между чтением SR1 и SR2
        temp = I2C1->SR2; (void)temp;
        __asm volatile ("cpsie i"); 

        timeout = I2C_TIMEOUT_MAX;
        while (!(I2C1->SR1 & I2C_SR1_RXNE)) {
            if (--timeout == 0) return false;
        }
        *data = I2C1->DR;
    } 
    else if (length == 2) {
        I2C1->CR1 |= I2C_CR1_POS;     
        I2C1->CR1 &= ~I2C_CR1_ACK;    
        
        // Очищаем флаг ADDR
        temp = I2C1->SR1; temp = I2C1->SR2; (void)temp;
        
        timeout = I2C_TIMEOUT_MAX;
        while (!(I2C1->SR1 & I2C_SR1_BTF)) {
            if (--timeout == 0) return false;
        }
        
        I2C1->CR1 |= I2C_CR1_STOP;    
        data[0] = I2C1->DR;            
        data[1] = I2C1->DR;            
        
        I2C1->CR1 &= ~I2C_CR1_POS;    
    }
    else {
        I2C1->CR1 |= I2C_CR1_ACK;
        
        // Очистка ADDR
        temp = I2C1->SR1; temp = I2C1->SR2; (void)temp;
        
        for (uint16_t i = 0; i < length - 2; i++) {
            timeout = I2C_TIMEOUT_MAX;
            while (!(I2C1->SR1 & I2C_SR1_RXNE)) {
                if (--timeout == 0) return false;
            }
            data[i] = I2C1->DR;
        }
        
        timeout = I2C_TIMEOUT_MAX;
        while (!(I2C1->SR1 & I2C_SR1_BTF)) {
            if (--timeout == 0) return false;
        }
        
        I2C1->CR1 &= ~I2C_CR1_ACK;
        I2C1->CR1 |= I2C_CR1_STOP;
        
        data[length - 2] = I2C1->DR;
        
        timeout = I2C_TIMEOUT_MAX;
        while (!(I2C1->SR1 & I2C_SR1_RXNE)) {
            if (--timeout == 0) return false;
        }
        data[length - 1] = I2C1->DR;
    }

    I2C1->CR1 |= I2C_CR1_ACK; // Возвращаем шину в дефолтный режим ACK
    return true;
}



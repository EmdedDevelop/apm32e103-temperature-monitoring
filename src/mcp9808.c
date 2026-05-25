#include "system.h"
#include "i2c.h"
#include "mcp9808.h"


static uint16_t GetValue(const uint8_t *data) {
    uint16_t value = ((uint16_t)data[0] << 8) | data[1];
    return value;
}


/**
 * @brief  Проверка наличия датчика MCP9808
 * @param  address: I2C адрес датчика
 * @retval true в случае успеха, false в противном случае
 */
static bool MCP9808_CheckDevice(uint8_t address) {
    uint8_t data[2];
    
    // Читаем Manufacturer ID
    if (!I2C_Read(address, MCP9808_REG_MANUF_ID, data, 2)) return false;
    uint16_t manuf_id = GetValue(data);
    
    // Читаем Device ID
    if (!I2C_Read(address, MCP9808_REG_DEVICE_ID, data, 2)) return false;
    uint16_t device_id = GetValue(data);         

    return (manuf_id == MICROCHIP_ID && device_id == MCP9808_ID);       
}


/**
 * @brief  Чтение окружающей температуры из датчика MCP9808
 * @param  address: I2C адрес датчика
 * @param  temperature: Указатель на переменную float, куда запишется температура
 * @retval true в случае успеха, false в случае проблем с I2C
 */
static bool MCP9808_ReadTemperature(uint8_t address, float *temperature) {
    uint8_t data[2];

    // Считываем 2 байта из регистра окружающей температуры
    if (!I2C_Read(address, MCP9808_REG_AMB_TEMP, data, 2)) {
        return false; 
    }
    uint16_t raw_reg = GetValue(data);

    // Сбрасываем биты D15-D13 (Tcrit, Tupper,Tlower)
    uint16_t temp_data = raw_reg & 0x1FFF;

    // Проверяем знак
    if (temp_data & 0x1000) { 
        // Температура отрицательная
        temp_data &= 0x0FFF; // Оставляем модуль температуры
        *temperature = (float)temp_data - 4096.0f;
    } 
    else {
        // Температура положительная
        *temperature = (float)temp_data;
    }

    // Переводим в градусы Цельсия
    // Цена деления младшего бита = 0.0625 (или 1/16) градуса
    *temperature = *temperature * 0.0625f;

    return true; 
}



// Инициализация MCP9808
bool MCP9808_Init(uint8_t address) {

    if (!MCP9808_CheckDevice(address)) {
        return false;
    }  
    // Оставляем PowerUp-настройки, 
    // поэтому в регистры датчика ничего не пишем
    
    return true;
}



/**
 * @brief  Чтение окружающей температуры с обоих датчиков
 * @param  temp: Указатель на массив float, куда запишется результат чтения
 * @retval 0 в случае успеха, либо:
 *         1 - первый датчик не прочитался;
 *         2 - второй датчик не прочитался;
 *         3 - оба датчика не прочитались.
 */
uint8_t ReadAllSensors(float *temp) { 
    
    uint8_t errors = NO_SENSOR_ERROR;
    
    if (!MCP9808_ReadTemperature(SENSOR0_ADDR, &temp[0])) 
       errors |= SENSOR0_ERROR;
    if (!MCP9808_ReadTemperature(SENSOR1_ADDR, &temp[1])) 
       errors |= SENSOR1_ERROR;
    
    return errors;
}


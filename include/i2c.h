#ifndef I2C_H
#define I2C_H


#define I2C_SPEED          100000 // Частота тактирования шины в Гц (Standard Mode)
#define I2C_TIMEOUT_MAX    0xFFFF // Количество итераций опроса флагов до аппаратного таймаута





void I2C_Init(void);
bool I2C_Write(uint8_t slave_addr, uint8_t reg_addr, const uint8_t* data, uint16_t length);
bool I2C_Read(uint8_t slave_addr, uint8_t reg_addr, uint8_t *data, uint16_t length);

#endif // I2C_H

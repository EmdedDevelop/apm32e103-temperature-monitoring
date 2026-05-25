#ifndef MCP9808_H
#define MCP9808_H


#define MICROCHIP_ID          0x0054  // Уникальный ID Microchip (Manufacturer ID) 
#define MCP9808_ID            0x0400  // Уникальный ID датчика MCP9808 (Device ID) 


// Адреса датчиков MCP9808 согласно 
// конфигурации линий А2,А1,А0
#define SENSOR0_ADDR           0x1B
#define SENSOR1_ADDR           0x1F


// Регистры MCP9808
#define MCP9808_REG_CONFIG      0x01
#define MCP9808_REG_AMB_TEMP    0x05
#define MCP9808_REG_MANUF_ID    0x06
#define MCP9808_REG_DEVICE_ID   0x07
#define MCP9808_REG_RESOLUTION  0x08





bool MCP9808_Init(uint8_t address);
uint8_t ReadAllSensors(float *temp);

#endif // MCP9808_H

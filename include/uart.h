#ifndef UART_H
#define UART_H


#define BAUDRATE 		115200 



void UART_Init(uint32_t baudrate);
void SendTempstoUART(uint8_t error, const float *temperature);
bool UART_CheckCommand(void);
void UART_SendSendorFault(uint8_t init_error);

#endif // UART_H

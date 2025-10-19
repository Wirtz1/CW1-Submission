#ifndef uarto
#define uarto
void uartInitialization(void);
void uartSetBaudRate(unsigned short baudRate);
void uartSendChar(unsigned char dataByte);
unsigned char uartReadData(void);
void uartReadString(char dataString[], unsigned char size);
unsigned char uartReadnumber(unsigned char size);
int uartByteReceiver(void);
void uartSendString(char dataString[])
#endif
#if !defined(__AVR_ATmega328P__)
#include <avr/io.h>
#endif

#include "uART.h"

#define _BV(bit) (1 << (bit))
#define bitIsSet(sfr, bit) (_SFR_BYTE(sfr) & _BV(bit))
#define bitIsClear(sfr, bit) (!(_SFR_BYTE(sfr) & _BV(bit)))

void uartInitialization(void)
{
    uartSetBaudRate(9600);
    UCSR0B = (1 << TXEN0) | (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uartSetBaudRate(unsigned short baudRate)
{
    unsigned short UBBR = ((F_CPU / 16) / baudRate) - 1;
    UBRR0L = (UBBR & 0xFF);
    UBRR0H = ((UBBR >> 8) & 0xFF);
}

void uartSendChar(unsigned char dataByte)
{
    while (!(UCSR0A & (1 << UDRE0)))
        ;
    UDR0 = dataByte;
}

unsigned char uartReadData(void)
{
    while (!(UCSR0A & (1 << RXC0)))
        ;
    return UDR0;
}

void uartReadString(char dataString[], unsigned char size)
{
    for (int i = 0; i < size; i++)
    {
        dataString[i] = uartReadData();
    }
}

unsigned char uartReadnumber(unsigned char size)
{
    unsigned char number = 0;
    while (UCSR0A & (1 << RXC0))
    {
        unsigned char READ_DATA = uartReadData();
        if (READ_DATA < '0' || READ_DATA > '9')
        {
            continue;
        }
        number = number * 10 + (READ_DATA - '0');
    }
    return number;
}

void uartSendString(char dataString[])
{
    int i;
    for (i = 0; dataString[i]; i++)
    {
        uartSendChar(dataString[i]);
    }
    return;
}

int uartByteReciever(void)
{
    if (UCSR0A & (1 << RXC0))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}